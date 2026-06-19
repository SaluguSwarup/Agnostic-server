#include <bits/stdc++.h>
#include "http_router.h"
using namespace std;


using Handler = HTTPResponse(*)(const HTTPRequest&);
unordered_map<HTTP_METHOD, unordered_map<string, Handler>,HTTPMethodHash> routes;

void add_route(HTTP_METHOD method,const string& path,Handler handler)
{
   routes[method][path]=handler;
   return ;
}

Handler get_handler(HTTP_METHOD method,const string& path)
{
  auto method_it=routes.find(method);
  if(method_it==routes.end()) return nullptr;
  auto handler=method_it->second.find(path);
  if(handler==method_it->second.end())
  return nullptr;
  return handler->second;  
}

HTTPResponse route_request(const HTTPRequest& request)
{
 auto handler=get_handler(request.request_line.method,request.request_line.path);
 if(handler==nullptr)
 {
    HTTPResponse R;
    R.status=HTTP_STATUS::NOT_FOUND;
    R.version=request.request_line.version;
    R.body="404 Not Found";
    return R;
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

string raw_request =
    "GET /hello HTTP/1.1\r\n"
    "Host: localhost\r\n"
    "\r\n";

 void init_routes()
    {
        add_route(
            HTTP_METHOD::GET,
            "/hello",
            harekrishna
        );
        add_route(HTTP_METHOD::POST,
            "/echo",
            echo);
    }
    


