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

void add_route(
    HTTP_METHOD method,
    const string& path,
    Handler handler
);

Handler get_handler(
    HTTP_METHOD method,
    const string& path
);

HTTPResponse route_request(
    const HTTPRequest& request
);

void init_routes();