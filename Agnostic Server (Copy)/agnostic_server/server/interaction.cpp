#include "interaction.h"
#include "http_router.h"
#include "static_files.h"
#include "js_runtime.h"

HTTPResponse process_request(
    const HTTPRequest& request
)
{
    HTTPResponse response =
        serve_static_file(
            request
        );

    if(response.status !=
       HTTP_STATUS::NOT_FOUND)
    {
        return response;
    }

    RouteInfo* route =
        get_route(
            request.request_line.method,
            request.request_line.path
        );

    if(route == nullptr)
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

    static JSEngine engine;

    if(
        !engine.load_script(
            route->script
        )
    )
    {
        HTTPResponse response;

        response.version =
            request.request_line.version;

        response.status =
            HTTP_STATUS::INTERNAL_SERVER_ERROR;

        response.body =
            "Failed to load script";

        return response;
    }

    return engine.execute_handler(
        route->handler,
        request
    );
}