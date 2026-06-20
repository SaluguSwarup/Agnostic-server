#include <bits/stdc++.h>
#include <filesystem>
#include <fstream>
#include <sstream>
#include "http_parser.h"
#include "http_serializer.h"
using namespace std;
namespace fs = std::filesystem;
HTTPResponse serve_static_file(const HTTPRequest& request);
