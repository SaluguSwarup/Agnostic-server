#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;
#define MAX_BLOCK 1
queue<int> task_queue;
mutex queue_mutex;
condition_variable cv;
vector<thread>workers;
void send_logic(int client_socket,const char* rep)
{
  const char* reply=rep;
  int bytes_sent=send(client_socket,reply,strlen(reply),0);  
}

void  handle_client(int client_socket)
{

  while(true)
  {  
  char buffer[100];
  int bytes_received=recv(client_socket,buffer,sizeof(buffer)-1,0);
  buffer[bytes_received]='\0';
  if(!strcmp(buffer,"Bon Voyage..\n"))
  break;
  cout<<buffer<<endl;
//   send_logic(client_socket,"Thanks for contacting..");
  //threads own the socket so each thread has to close it as well..
  }
  close(client_socket);
  cout<<"Client disonnected"<<endl;
}

void worker_thread()
{
  while(true)
  {
   unique_lock<mutex>lock(queue_mutex); 
   cv.wait(lock,[](){return !task_queue.empty();});
   int client_socket=task_queue.front();
   task_queue.pop();
   lock.unlock();
   handle_client(client_socket);
  }  
}

int main()
{
 int server_socket=socket(AF_INET,SOCK_STREAM,0);
 sockaddr_in server_address;
 memset(&server_address,0,sizeof(server_address));   
 server_address.sin_family=AF_INET;
 server_address.sin_addr.s_addr=INADDR_ANY;
 server_address.sin_port=htons(8080);
 cout<<bind(server_socket,(sockaddr*)(&server_address),sizeof(server_address))<<endl;
 cout<< listen(server_socket,10)<<endl;
 cout<<"Server listening on port 8080\n"<<endl;
 //so that only accept is given to threads..
 for(int i=0;i<4;i+=1)
 workers.emplace_back(worker_thread);
 while(true)
 {
   sockaddr_in client_address;
   socklen_t client_address_size=sizeof(client_address);
   int client_socket=accept(server_socket,(sockaddr*)&client_address,&client_address_size); 
   {
    cout<<"Client Connected"<<endl;
    {
        std::lock_guard<std::mutex> lock(queue_mutex);
        task_queue.push(client_socket);
    }
    cv.notify_one();
   }
 }
 close(server_socket);
 return 0;
}