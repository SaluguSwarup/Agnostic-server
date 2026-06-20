#include "http_common.h"
#include "http_parser.h"
#include "http_router.h"
#include "http_serializer.h"
#include "static_files.h"
#include "js_runtime.h"


extern JSEngine js;

HTTPResponse process_request(
    const HTTPRequest& request);
