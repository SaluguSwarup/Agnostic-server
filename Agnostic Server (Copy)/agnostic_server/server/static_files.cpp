#include "static_files.h"
string resolve_static_path(const string& request_path)
{
  if(request_path=="/")  
  return "public/index.html";
  else
  return  "public"+request_path;  
}


//basic but to be extended
bool file_auth(const string& file_path)
{
    return fs::exists(file_path);
}



string read_File(const string& file_path)
{
 ifstream file(file_path);
 stringstream ss;
 ss<<file.rdbuf();
 return ss.str();
}


unordered_map<string,string>allowed_content_types=
{
  {".html","text/html"},
  {".css","text/css"},
  {".js","text/javascript"},
  {".txt","text/plain"} 
};

string get_content_type(const string& file_path)
{
  string ext=fs::path(file_path).extension().string();//as it retuns path obeject..
  auto it =allowed_content_types.find(ext);
  if(it==allowed_content_types.end())
  return "application/octet-stream";
  else 
   return it->second;   
}

HTTPResponse serve_static_file(const HTTPRequest& request)
{
  string file_path=resolve_static_path(request.request_line.path);
  HTTPResponse R;  
  R.version=request.request_line.version;//current version mimics the request verions as same system
  if(!file_auth(file_path)) 
  {
    R.status=HTTP_STATUS::NOT_FOUND;
    R.body="File Not found error";
  }
  else
  {
    R.status=HTTP_STATUS::OK;
    R.headers={{"Content-Type",get_content_type(file_path)}};
    R.body=read_File(file_path);
  }
  return R;  
}



// bool is_safe_path(...);
//cahcing
//bool is_regular_file(...)

