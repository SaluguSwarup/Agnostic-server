#include "http_common.h"
#include "static_files.h"
#include "http_router.h"
#include "js_runtime.h"


HTTPResponse process_request(
    const HTTPRequest& request)
{
    HTTPResponse response =
        serve_static_file(request);

    if(response.status ==
       HTTP_STATUS::NOT_FOUND)
    {
        RouteInfo* route =
            get_route(
                request.request_line.method,
                request.request_line.path
            );

        if(route == nullptr)
        {
            return response;
        }

        JSEngine js;

        bool ok =
            js.execute_script(
                route->script
            );

        if(!ok)
        {
            HTTPResponse r;

            r.version =
                HTTP_VERSION::HTTP1_1;

            r.status =
                HTTP_STATUS::INTERNAL_SERVER_ERROR;

            r.body =
                "Script load failed";

            return r;
        }

        return js.execute_handler(
            route->handler,
            request
        );
    }

    return response;
}