#include "js_runtime.h"
#include "http_common.h"
string method_to_string(
    HTTP_METHOD method)
{
    switch(method)
    {
        case HTTP_METHOD::GET:
            return "GET";

        case HTTP_METHOD::POST:
            return "POST";
        default:
            return "UNKNOWN";
    }
}

JSEngine::JSEngine()
{
    cout<<"HI"<<endl;
    runtime = JS_NewRuntime();
    context = JS_NewContext(runtime);
}

JSEngine::~JSEngine()
{
    cout<<"BBYE"<<endl;
    JS_FreeContext(context);
    JS_FreeRuntime(runtime);
}

string readFile(const string& file_path)
{
 ifstream file(file_path);
 stringstream ss;
 ss<<file.rdbuf();
 return ss.str();
}

bool JSEngine::eval_source(
    const string& source,
    const string& filename)
{
    JSValue result =
        JS_Eval(
            context,
            source.c_str(),
            source.size(),
            filename.c_str(),
            JS_EVAL_TYPE_GLOBAL
        );

    if(JS_IsException(result))
    {
        JSValue exception =
            JS_GetException(context);

        const char* error =
            JS_ToCString(
                context,
                exception
            );

        cout
            << "JS ERROR: "
            << error
            << endl;

        JS_FreeCString(
            context,
            error
        );

        JS_FreeValue(
            context,
            exception
        );

        JS_FreeValue(
            context,
            result
        );

        return false;
    }

    JS_FreeValue(
        context,
        result
    );

    return true;
}

//since i am geeting ownership of global this i need to free it later
int JSEngine::get_global_int(const string& name)
{
    JSValue globalThis =
        JS_GetGlobalObject(context);

    JSValue value =
        JS_GetPropertyStr(
            context,
            globalThis,
            name.c_str()
        );
    int result = 0;
    if(JS_ToInt32(
           context,
           &result,
           value) < 0)
    {
        result = 0;
    }
    JS_FreeValue(
        context,
        value
    );
    JS_FreeValue(
        context,
        globalThis
    );
    return result;
}

string JSEngine::get_global_string(const string& name)
{
    JSValue globalThis =
        JS_GetGlobalObject(context);
    JSValue value =
        JS_GetPropertyStr(
            context,
            globalThis,
            name.c_str()
        );
    const char* cstr =
        JS_ToCString(
            context,
            value
        );
    string result = "";
    if(cstr != nullptr)
    {
        result = cstr;
        JS_FreeCString(
            context,
            cstr
        );
    }
    JS_FreeValue(
        context,
        value
    );
    JS_FreeValue(
        context,
        globalThis
    );
    return result;
}


JSValue JSEngine::get_handler(
    const string& handler_name)
{
    JSValue globalThis =
        JS_GetGlobalObject(context);

    JSValue handler =
        JS_GetPropertyStr(
            context,
            globalThis,
            handler_name.c_str()
        );

    JS_FreeValue(
        context,
        globalThis
    );

    if(!JS_IsFunction(
           context,
           handler
       ))
    {
        JS_FreeValue(
            context,
            handler
        );

        return JS_UNDEFINED;
    }

    return handler;
}

JSValue JSEngine::create_js_request(
    const HTTPRequest& request)
{
    JSValue req =
        JS_NewObject(context);

    JS_SetPropertyStr(
        context,
        req,
        "method",
        JS_NewString(
            context,
            method_to_string(
                request.request_line.method
            ).c_str()
        )
    );

    JS_SetPropertyStr(
        context,
        req,
        "path",
        JS_NewString(
            context,
            request.request_line.path.c_str()
        )
    );

    JS_SetPropertyStr(
        context,
        req,
        "body",
        JS_NewString(
            context,
            request.body.c_str()
        )
    );

    return req;
}


JSValue JSEngine::create_js_response()
{
    JSValue res =
        JS_NewObject(context);

    JS_SetPropertyStr(
        context,
        res,
        "status",
        JS_NewInt32(
            context,
            200
        )
    );

    JS_SetPropertyStr(
        context,
        res,
        "body",
        JS_NewString(
            context,
            ""
        )
    );

    return res;
}


HTTPResponse JSEngine::extract_response(
    JSValue res)
{
    HTTPResponse response;

    response.version =
        HTTP_VERSION::HTTP1_1;

    JSValue status =
        JS_GetPropertyStr(
            context,
            res,
            "status"
        );

    JSValue body =
        JS_GetPropertyStr(
            context,
            res,
            "body"
        );

    int status_code = 200;

    JS_ToInt32(
        context,
        &status_code,
        status
    );

    response.status =
        static_cast<HTTP_STATUS>(
            status_code
        );

    const char* body_str =
        JS_ToCString(
            context,
            body
        );

    if(body_str)
    {
        response.body =
            body_str;

        JS_FreeCString(
            context,
            body_str
        );
    }

    JS_FreeValue(
        context,
        status
    );

    JS_FreeValue(
        context,
        body
    );

    return response;
}


HTTPResponse JSEngine::execute_handler(
    const string& handler_name,
    const HTTPRequest& request)
{
    cout
    << "ENTERED EXECUTE_HANDLER"
    << endl;
    JSValue handler =
        get_handler(
            handler_name
        );

    if(JS_IsUndefined(handler))
    {
        HTTPResponse response;

        response.version =
            HTTP_VERSION::HTTP1_1;

        response.status =
            HTTP_STATUS::INTERNAL_SERVER_ERROR;

        response.body =
            "Handler not found";

        return response;
    }

    JSValue req =
        create_js_request(
            request
        );

    JSValue res =
        create_js_response();

    JSValue argv[] =
    {
        req,
        res
    };

    JSValue result =
        JS_Call(
            context,
            handler,
            JS_UNDEFINED,
            2,
            argv
        );

    JS_FreeValue(
        context,
        handler
    );

    JS_FreeValue(
        context,
        req
    );

    if(JS_IsException(result))
    {
        JS_FreeValue(
            context,
            result
        );

        JS_FreeValue(
            context,
            res
        );

        HTTPResponse response;

        response.version =
            HTTP_VERSION::HTTP1_1;

        response.status =
            HTTP_STATUS::INTERNAL_SERVER_ERROR;

        response.body =
            "JavaScript Exception";

        return response;
    }

    JS_FreeValue(
        context,
        result
    );

    HTTPResponse response =
        extract_response(
            res
        );

    JS_FreeValue(
        context,
        res
    );

    return response;
}


bool JSEngine::execute_script(const string& path)
{
    cout << "Loading: " << path << endl;

    string source = readFile(path);

    cout << "Source size: "
         << source.size()
         << endl;

cout << "-----SOURCE-----" << endl;
cout << source << endl;
cout << "----------------" << endl;
    return eval_source(
        source,
        path
    );
}
