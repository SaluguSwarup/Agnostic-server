#pragma once

#include "http_common.h"

HTTPRequest parse_http_request(
    const string& raw_request
);
