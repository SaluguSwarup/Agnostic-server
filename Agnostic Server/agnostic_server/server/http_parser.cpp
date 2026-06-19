#include <bits/stdc++.h>
#include "http_parser.h"
using namespace std;


map<string,HTTP_METHOD> methods =
{
    {"GET",HTTP_METHOD::GET},
    {"POST",HTTP_METHOD::POST}
};

map<string,HTTP_VERSION>versions={{"HTTP/1.1",HTTP_VERSION::HTTP1_1},{"HTTP/1.0",HTTP_VERSION::HTTP1}};

//will use KMP later to do the string matching
vector<string> split(const string& text,const string& delimiter,int instances)
{
 if(delimiter.size()>text.size() || (!delimiter.size()) || (!text.size())) return {text};   
 vector<string>tokens;
 int t=text.size();
 int d=delimiter.size();
 string curr="";
 for(int i=0;i<t;)
 {  
  bool flag=true;  
  if(instances && i<=t-d)
  {
  for(int x=0;(x<d);x+=1)
  {
   if(text[i+x]!=delimiter[x])
   {
    flag=false;
    break;
   } 
  } 
  }
  else
  flag=false;
  //
  if(flag)
  {
   instances-=1; 
   tokens.push_back(curr);
   curr="";
   i=i+d;
  }
  else
   {
    curr+=text[i];
    i+=1;
   } 
 }
 tokens.push_back(curr);
 return tokens;
}


string trim(const string& text)
{
  if(text.size()==0) return text;
  set<char>whitespaces={' ','\t','\r','\n'};  
  int n=text.size();
  int start=0;//before start everything is whitespace
  while((start<n) && whitespaces.find(text[start])!=whitespaces.end())
   start+=1; 
  if(start==n)return "";
  int end=n-1;//before end everything is whitepace  
  while( (end>=start) && whitespaces.find(text[end])!=whitespaces.end())
    end-=1;
  return text.substr(start,end-start+1);
}


vector<string>extract_request(string request)
{
  //empty request returns empty string..  
  return split(request,"\r\n",request.size());  
}

//const can bind to temproay objects... thus no error 
vector<string>non_empty_tokens(const vector<string>&tokens)
{
 vector<string>non_empty;
 for(auto x :tokens)
 {
   if((x.size()))
   non_empty.push_back(x); 
 }
 return non_empty;
}

RequestLine parse_request_line(const string& line)
{
 RequestLine request_line_object;
 vector<string>tokens=non_empty_tokens(split(line," ",line.size()));   
 if(tokens.size()!=3)
 return {HTTP_METHOD::INVALID,"",HTTP_VERSION::INVALID};
 if(methods.find(tokens[0])==methods.end())
 return {HTTP_METHOD::INVALID,"",HTTP_VERSION::INVALID};
 request_line_object.method=methods[tokens[0]];
 request_line_object.path=tokens[1];
 if(versions.find(tokens[2])==versions.end())
 return {HTTP_METHOD::INVALID,"",HTTP_VERSION::INVALID};
 request_line_object.version=versions[tokens[2]];
 return request_line_object;
}

Header parse_header(const string& line)
{
 Header return_val;   
 vector<string>tokens=split(trim(line),":",1);  
//  if(tokens.size()!=2 ||(headers.find(trim(tokens[0]))==headers.end())) return {""}; 
 if(tokens.size()!=2) return {"",""}; 
 return_val.name=trim(tokens[0]);
 return_val.value=trim(tokens[1]);
 return return_val;
}

// vector<Header> parse_headers(const vector<string>& lines)
// {
//  vector<Header>r_vector; 
//  for(int i=0;i<lines.size();i+=1)
//   r_vector.push_back(parse_header(lines[i]));  
//  return r_vector;
// }


HTTPRequest parse_http_request(const string& raw_request)
{
    HTTPRequest request;
    vector<string>lines=extract_request(raw_request);
    request.request_line =parse_request_line(lines[0]); 
    int bdy=lines.size();
    for(int i=1;i<(int)lines.size();i+=1)
    {
      if(lines[i].size())
      request.headers.push_back(parse_header(lines[i]));
      else
      {
        bdy=i;
        break;
      }
    }
    for(int i=bdy+1;i<(int)lines.size();i+=1)
    {
        request.body=request.body+lines[i];
        if(i!=(int)lines.size()-1)
        request.body+="\r\n";
    }       
    return request;
}

