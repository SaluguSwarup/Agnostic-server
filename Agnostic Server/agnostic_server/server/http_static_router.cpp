#include <bits/stdc++.h>
#include "http_router.h"

using namespace std;

using Handler =
    HTTPResponse(*)(const HTTPRequest&);

unordered_map<
    HTTP_METHOD,
    unordered_map<string, Handler>,
    HTTPMethodHash
> static_routes;

void add_route(
    HTTP_METHOD method,
    const string& path,
    Handler handler
)
{
    static_routes[method][path] =
        handler;
}

Handler get_static_route(
    HTTP_METHOD method,
    const string& path
)
{
    auto method_it =
        static_routes.find(method);

    if(method_it ==
       static_routes.end())
    {
        return nullptr;
    }

    auto handler =
        method_it->second.find(path);

    if(handler ==
       method_it->second.end())
    {
        return nullptr;
    }

    return handler->second;
}

HTTPResponse route_request(
    const HTTPRequest& request)
{
    Handler handler =
        get_static_route(
            request.request_line.method,
            request.request_line.path
        );

    if(handler == nullptr)
    {
        HTTPResponse response;

        response.version =
            request.request_line.version;

        response.status =
            HTTP_STATUS::NOT_FOUND;

        response.body =
            "404 Not Found";

        return response;
    }

    return handler(request);
}

HTTPResponse harekrishna(const HTTPRequest& request)
{
    HTTPResponse response;
    response.version =
        HTTP_VERSION::HTTP1_1;
    response.status =
        HTTP_STATUS::OK;
    response.body =
        "Hare Krishna!!\n";
    return response;
}

HTTPResponse echo(const HTTPRequest& request)
{
    cout<<request.body<<endl;
    HTTPResponse response;
    response.version =
        HTTP_VERSION::HTTP1_1;
    response.status =
        HTTP_STATUS::OK;
    response.body =
        "OK!!\n";
    return response;
  
}


void init_sroutes()
{
    add_route(
        HTTP_METHOD::GET,
        "/hello",
        harekrishna
    );

    add_route(
        HTTP_METHOD::POST,
        "/echo",
        echo
    );
    
}
