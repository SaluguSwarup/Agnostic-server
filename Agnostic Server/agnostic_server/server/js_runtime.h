#include <fstream>
#include <iostream>
#include <sstream>
#include "http_common.h"
#include "quickjs/quickjs.h"

using namespace std;

extern "C"
{
#include "quickjs/quickjs.h"
}


class JSEngine
{
public:
    JSRuntime* runtime;
    JSContext* context;
    JSValue create_js_request(const HTTPRequest& request);
    JSValue create_js_response();
    HTTPResponse extract_response(JSValue res);

    JSEngine();
    ~JSEngine();
    bool execute_script(const string& path);
    JSValue get_global_object();
    bool eval_source(const string& source,const string& filename);
    JSValue get_global_property(JSValue globalThis,const string& name);
    int get_global_int(const string& name);
    string get_global_string(const string& name);
    JSValue get_handler(const string& handler_name);
    HTTPResponse execute_handler(
        const string& handler_name,
        const HTTPRequest& request);
        // );
};

