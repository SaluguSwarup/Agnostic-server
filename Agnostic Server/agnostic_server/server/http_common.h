#pragma once
#include <bits/stdc++.h>
using namespace std;

enum class HTTP_METHOD
{
    GET=0,
    POST=1,
    INVALID=-1
};

enum class HTTP_VERSION
{
    HTTP1=0,
    HTTP1_1=1,
    INVALID=-1
};

enum class HTTP_STATUS
{
    OK=200,
    NOT_FOUND=404,
    INTERNAL_SERVER_ERROR=500
};

struct RequestLine
{
    HTTP_METHOD method;
    string path;
    HTTP_VERSION version;
};

struct Header
{
    string name;
    string value;
};

struct HTTPRequest
{
    RequestLine request_line;
    vector<Header> headers;
    string body;
};

struct ResponseHeader
{
    string name;
    string value;
};


//later make repsose header as undoredrd map 
//for o(1) lookup 
struct HTTPResponse
{
    HTTP_VERSION version;
    HTTP_STATUS status;
    vector<ResponseHeader> headers;
    string body;
};

using Handler =
    HTTPResponse(*)(const HTTPRequest&);

void init_droutes();
void init_sroutes();    