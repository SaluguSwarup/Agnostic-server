#include <bits/stdc++.h>
using namespace std;
#include "http_serializer.h"

string version_to_string(HTTP_VERSION version)
{
    switch (version)
    {
    case HTTP_VERSION::HTTP1:
        return "HTTP/1.0";
    case HTTP_VERSION::HTTP1_1:
        return  "HTTP/1.1";
    default:
        return "UNKNOWN";
    };
    
}

string status_to_string(HTTP_STATUS status)
{
    switch (status)
    {
    case HTTP_STATUS::OK:
        return "OK";
    case HTTP_STATUS::NOT_FOUND:
        return  "NOT FOUND";
    case HTTP_STATUS::INTERNAL_SERVER_ERROR:
        return  "INTERNAL SERVER ERROR";
    default:
        return "UNKNOWN";
    };
}

string serialize_status_line(HTTP_VERSION version,HTTP_STATUS status)
{
 return  version_to_string(version)+" "+to_string(static_cast<int>(status))+" "+status_to_string(status)+"\r\n";  
}

string serialize_header(const ResponseHeader& header)
{
    return header.name+" : "+header.value+"\r\n";
}

string serialize_headers(const vector<ResponseHeader>& headers)
{
  string header_combined="";  
  for(auto &h :headers)
  header_combined=header_combined+serialize_header(h);  
  return header_combined;
}

void add_content_length(HTTPResponse&response)
{  
  ResponseHeader R;
  R.name="Content-Length";
  R.value=to_string(response.body.size());
  response.headers.push_back(R);
}

void normalize_response(HTTPResponse& response)
{   
 map<string,void(*)(HTTPResponse&)>neccessary;    
 neccessary["Content-Length"]=add_content_length;
 set<string>headers;
 for(auto [name,v] :response.headers)
 headers.insert(name);  

 for(auto [h,val]:neccessary)
 {
   if(headers.find(h)==headers.end())
   neccessary[h](response);
 }
}

string serialize_response(HTTPResponse& response)
{
    normalize_response(response);
    string status_line=serialize_status_line(response.version,response.status);   
    string headers=serialize_headers(response.headers);
    return status_line+headers+"\r\n"+response.body;
}   
