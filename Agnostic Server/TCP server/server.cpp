#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cerrno>
using namespace std;
#define MAX_BLOCK 1


void send_logic(int client_socket,const char* rep)
{
  const char* reply=rep;
  int bytes_sent=send(client_socket,reply,strlen(reply),0);  
}

int  receive_logic(int client_socket)
{
  char buffer[4096];
  int bytes_received=recv(client_socket,buffer,sizeof(buffer)-1,0);
  buffer[bytes_received]='\0';
  if(!strcmp(buffer,"Bon Voyage..\n"))
  return 0;
  for(auto x: buffer)
  cout<<x<<" ";
  send_logic(client_socket,"Thanks for contacting..");
  return 1;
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
 while(true)
 {
   sockaddr_in client_address;
   socklen_t client_address_size=sizeof(client_address);
   int client_socket=accept(server_socket,(sockaddr*)&client_address,&client_address_size); 
   cout<<"Client Connected"<<endl;
   while(true)
   {
   if(receive_logic(client_socket)) 
   send_logic(client_socket,"Thanks for connecting\n");
   else
   break;
   }
   //close(client_socket);
   //cout<<"Client disonnected"<<endl;
 }
 close(server_socket);
 return 0;
}