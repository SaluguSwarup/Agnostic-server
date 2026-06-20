#pragma once
#include "http_common.h"


struct HTTPMethodHash
{
    size_t operator()(HTTP_METHOD method) const
    {
        return hash<int>()(
            static_cast<int>(method)
        );
    }
};

struct RouteInfo
{
    string script;
    string handler;
};

void add_route(
    HTTP_METHOD method,
    const string& path,
    const string& script,
    const string& handler
);

RouteInfo* get_route(
    HTTP_METHOD method,
    const string& path
);


void init_routes();