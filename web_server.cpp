/*
multithreaded web server..
proxy_parse.h is used to handle the parsing of HTTP requests. Since any HTTP request received by the server contains multiple components—such as the protocol, headers, and body—this library allows the program to extract and parse these elements, including the host, port, and path, which are necessary for the proxy to function correctly
*/
#include "proxy_parse.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <time.h>
#include <sys/wait.h>
#include <errno.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>
#define MAX_BYTES 4096    //max allowed size of request/response
#define MAX_CLIENTS 400     //max number of client requests served at a time
#define MAX_SIZE 200*(1<<20)     //size of the cache
#define MAX_ELEMENT_SIZE 10*(1<<20)     //max size of an element in cache
#include <bits/stdc++.h>
using namespace std;
//linked list of caches..
struct cache_element{
   char*data;
   int len;
   char*url;
   time_t lru_time; //to allow lru based eviction startegy 
   cache_element*next; 
};




//my functions that i will create
cache_element* find(char *url);
int add_cache_element(char* data,int size,char* url);
void remove_cache_element();



int port_number=8080;//my server port
int proxy_socketId;
pthread_t tid[MAX_CLIENTS];

//since lru element is the shared element..
sem_t seamaphore; //as it can have multiple values..
pthread_mutex_t _lock; 

cache_element* head;
int cache_size;

 


void * thread_fn(void* socket_new)
{
  sem_wait(&seamaphore);
  int* p;
  sem_getvalue(&seamaphore,p);
  printf("SEMAPHORE VALUE IS :%d\n",p);
  int *t=(int*)socket_new;
  int socket=*t;  
  int byte_send_client,len;
  char* buffer=(char*)calloc(MAX_BYTES,sizeof(char));
  bzero(buffer,MAX_BYTES);
  byte_send_client=recv(socket,buffer,MAX_BYTES,0);
  while(byte_send_client>0)
  {
    len=strlen(buffer);
    if(strstr(buffer,"\r\n\r\n")==NULL)
     byte_send_client=recv(socket,buffer+len,MAX_BYTES-len,0);  
    else
    break;
  }
  char *tempreq=(char*)malloc(strlen(buffer)*sizeof(char)+1);
  for(int i=0;i<strlen(buffer);i+=1)
  tempreq[i]=buffer[i];
  cache_element *temp=find(tempreq);
  if(temp!=NULL)
  {
   int size=temp->len/(sizeof(char)); 
   int pos=0;
   char response[MAX_BYTES];
   while(pos<size)
   {
     //send out in bathces of MAX_BYTES
     bzero(response,MAX_BYTES);
     for(int i=0;i<MAX_BYTES;i+=1)
     {
        response[i]=temp->data[i];
        pos+=1;
     }   
     send(socket,response,MAX_BYTES,0);
   }
   printf("Data Retrived from the cache\n");
   printf("%s\n\n",response);
  }
  else if(byte_send_client>0)
  { 
   len=strlen(buffer);
   ParsedRequest *request=ParsedRequest_create();
   if(ParsedRequest_parse(request,buffer,len)<0)
    printf("parsing failed\n");
   else
   {
    bzero(buffer,MAX_BYTES);
    if(!strcmp(request->method,"GET"))
    {
      //works only for HTTP1.0  so check it  
      if(request->host && request->path && checkHTTPversion(request->version)==1)
      {
       byte_send_client=handle_request(socket,request,tempreq);
       if(byte_send_client==-1)
        sendErrorMessage(socket,500);//server error
       else
        sendErrorMessage(socket,500);//proxy server error
        }  
    }
    else
    printf("This code supports only GET requests");
   } 
   ParsedRequest_destroy(request);
  }
  else if(byte_send_client==0) //not -ve but 0
    printf("Client has disconnneted");
  shutdown(socket,SHUT_RDWR);
  close(socket);
  free(buffer);
  sem_post(&seamaphore);
  sem_getvalue(&seamaphore,p);
  printf("Semaphore post value is %d",p);
  free(tempreq);
  return NULL;
}


int main(int argc, char * argv[]) {

	int client_socketId, client_len; // client_socketId == to store the client socket id
	struct sockaddr_in server_addr, client_addr; // Address of client and server to be assigned

    sem_init(&seamaphore,0,MAX_CLIENTS); // Initializing seamaphore and lock
    pthread_mutex_init(&_lock,NULL); // Initializing lock for cache
    

	if(argc == 2)        //checking whether two arguments are received or not
	{
		port_number = atoi(argv[1]);
	}
	else
	{
		printf("Too few arguments\n");
		exit(1);
	}

	printf("Setting Proxy Server Port : %d\n",port_number);

    //creating the proxy socket
	proxy_socketId = socket(AF_INET, SOCK_STREAM, 0);

	if( proxy_socketId < 0)
	{
		perror("Failed to create socket.\n");
		exit(1);
	}

    int reuse =1;
	if (setsockopt(proxy_socketId, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuse, sizeof(reuse)) < 0) 
        perror("setsockopt(SO_REUSEADDR) failed\n");
    
    bzero((char*)&server_addr, sizeof(server_addr));  
	server_addr.sin_family = AF_INET;
	server_addr.sin_port = htons(port_number); // Assigning port to the Proxy
	server_addr.sin_addr.s_addr = INADDR_ANY; // Any available adress assigned
    
    if( bind(proxy_socketId, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0 )
	{
		perror("Port is not free\n");
		exit(1);
	}
    printf("Binding on port: %d\n",port_number);
    int listen_status = listen(proxy_socketId, MAX_CLIENTS);
    if(listen_status < 0 )
	{
		perror("Error while Listening !\n");
		exit(1);
	}
    int i = 0; // Iterator for thread_id (tid) and Accepted Client_Socket for each thread
	int Connected_socketId[MAX_CLIENTS];   // This array stores socket descriptors of connected clients
        // Infinite Loop for accepting connections
	while(1)
	{
		
		bzero((char*)&client_addr, sizeof(client_addr));			// Clears struct client_addr
		client_len = sizeof(client_addr); 

        // Accepting the connections
		client_socketId = accept(proxy_socketId, (struct sockaddr*)&client_addr,(socklen_t*)&client_len);	// Accepts connection
		if(client_socketId < 0)
		{
			fprintf(stderr, "Error in Accepting connection !\n");
			exit(1);
		}
		else{
			Connected_socketId[i] = client_socketId; // Storing accepted client into array
		}

        struct sockaddr_in* client_pt = (struct sockaddr_in*)&client_addr;
		struct in_addr ip_addr = client_pt->sin_addr;
		char str[INET_ADDRSTRLEN];										// INET_ADDRSTRLEN: Default ip address size
		inet_ntop( AF_INET, &ip_addr, str, INET_ADDRSTRLEN );
		printf("Client is connected with port number: %d and ip address: %s \n",ntohs(client_addr.sin_port), str);
		//printf("Socket values of index %d in main function is %d\n",i, client_socketId);
		pthread_create(&tid[i],NULL,thread_fn, (void*)&Connected_socketId[i]); // Creating a thread for each client accepted
		i++; 
     }
    close(proxy_socketId);									// Close socket
 	return 0;       
}