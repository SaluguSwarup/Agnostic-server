#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <thread>
#include <mutex>
#include <condition_variable>
// #include "http_common.h"
#include "http_parser.h"
#include "http_router.h"
#include "http_serializer.h"
#include "static_files.h"
#include "interaction.h"

using namespace std;
#define MAX_BLOCK 1
queue<int> task_queue;
mutex queue_mutex;
condition_variable cv;
vector<thread> workers;
