#include <fstream>
#include <iostream>
#include <sstream>
#include "http_common.h"

using namespace std;

extern "C"
{
#include "quickjs/quickjs.h"
}


class JSEngine
{
private:
    JSRuntime* runtime;
    JSContext* context;

    JSValue create_js_request(const HTTPRequest& request);
    JSValue create_js_response();
    HTTPResponse extract_response(JSValue res);

public:
    JSEngine();
    ~JSEngine();

    bool has_handler(string handle);
    bool load_script(const string& path);
    HTTPResponse execute_handler(
        string handle,
        const HTTPRequest& request
    );
};
