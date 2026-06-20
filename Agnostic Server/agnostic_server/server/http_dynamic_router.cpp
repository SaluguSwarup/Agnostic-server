#include <bits/stdc++.h>
#include "http_router.h"

using namespace std;

unordered_map<
    HTTP_METHOD,
    unordered_map<string, RouteInfo>,
    HTTPMethodHash
> routes;

void add_route(
    HTTP_METHOD method,
    const string& path,
    const string& script,
    const string& handler
)
{
    routes[method][path].script =
        script;

    routes[method][path].handler =
        handler;
}

RouteInfo* get_route(
    HTTP_METHOD method,
    const string& path
)
{
    auto method_it =
        routes.find(method);

    if(method_it ==
       routes.end())
    {
        return nullptr;
    }

    auto route =
        method_it->second.find(path);

    if(route ==
       method_it->second.end())
    {
        return nullptr;
    }

    return &(route->second);
}

void init_droutes()
{
    add_route(
        HTTP_METHOD::GET,
        "/hello",
        "testing/hello.js",
        "handle"
    );
}