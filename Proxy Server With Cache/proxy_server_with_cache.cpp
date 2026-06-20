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
   time_t lru_time_track; //to allow lru based eviction startegy 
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


int sendErrorMessage(int socket, int status_code)
{
	char str[1024];
	char currentTime[50];
	time_t now = time(0);

	struct tm data = *gmtime(&now);
	strftime(currentTime,sizeof(currentTime),"%a, %d %b %Y %H:%M:%S %Z", &data);

	switch(status_code)
	{
		case 400: snprintf(str, sizeof(str), "HTTP/1.1 400 Bad Request\r\nContent-Length: 95\r\nConnection: keep-alive\r\nContent-Type: text/html\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>400 Bad Request</TITLE></HEAD>\n<BODY><H1>400 Bad Rqeuest</H1>\n</BODY></HTML>", currentTime);
				  printf("400 Bad Request\n");
				  send(socket, str, strlen(str), 0);
				  break;

		case 403: snprintf(str, sizeof(str), "HTTP/1.1 403 Forbidden\r\nContent-Length: 112\r\nContent-Type: text/html\r\nConnection: keep-alive\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>403 Forbidden</TITLE></HEAD>\n<BODY><H1>403 Forbidden</H1><br>Permission Denied\n</BODY></HTML>", currentTime);
				  printf("403 Forbidden\n");
				  send(socket, str, strlen(str), 0);
				  break;

		case 404: snprintf(str, sizeof(str), "HTTP/1.1 404 Not Found\r\nContent-Length: 91\r\nContent-Type: text/html\r\nConnection: keep-alive\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>404 Not Found</TITLE></HEAD>\n<BODY><H1>404 Not Found</H1>\n</BODY></HTML>", currentTime);
				  printf("404 Not Found\n");
				  send(socket, str, strlen(str), 0);
				  break;

		case 500: snprintf(str, sizeof(str), "HTTP/1.1 500 Internal Server Error\r\nContent-Length: 115\r\nConnection: keep-alive\r\nContent-Type: text/html\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>500 Internal Server Error</TITLE></HEAD>\n<BODY><H1>500 Internal Server Error</H1>\n</BODY></HTML>", currentTime);
				  //printf("500 Internal Server Error\n");
				  send(socket, str, strlen(str), 0);
				  break;

		case 501: snprintf(str, sizeof(str), "HTTP/1.1 501 Not Implemented\r\nContent-Length: 103\r\nConnection: keep-alive\r\nContent-Type: text/html\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>404 Not Implemented</TITLE></HEAD>\n<BODY><H1>501 Not Implemented</H1>\n</BODY></HTML>", currentTime);
				  printf("501 Not Implemented\n");
				  send(socket, str, strlen(str), 0);
				  break;

		case 505: snprintf(str, sizeof(str), "HTTP/1.1 505 HTTP Version Not Supported\r\nContent-Length: 125\r\nConnection: keep-alive\r\nContent-Type: text/html\r\nDate: %s\r\nServer: VaibhavN/14785\r\n\r\n<HTML><HEAD><TITLE>505 HTTP Version Not Supported</TITLE></HEAD>\n<BODY><H1>505 HTTP Version Not Supported</H1>\n</BODY></HTML>", currentTime);
				  printf("505 HTTP Version Not Supported\n");
				  send(socket, str, strlen(str), 0);
				  break;

		default:  return -1;

	}
	return 1;
}



int checkHTTPversion(char *msg)
{
	int version = -1;
	if(strncmp(msg, "HTTP/1.1", 8) == 0)
		version = 1;
	else if(strncmp(msg, "HTTP/1.0", 8) == 0)			
		version = 1;										// Handling this similar to version 1.1
	else
		version = -1;
	return version;
}

int connectRemoteServer(char * host_addr,int port_num)
{
 int remoteSocekt=socket(AF_INET,SOCK_STREAM,0);
 if(remoteSocekt<0)
 {
  printf("ERROR CREATING SOCKETS");  
  return -1;
 }

 struct hostent *host = gethostbyname(host_addr);	
 if(host == NULL)
 {
     printf("No such host exists.\n");	
     return -1;
 }
 struct  sockaddr_in server_addr;
 bzero((char*)&server_addr,sizeof(server_addr));
 server_addr.sin_family=AF_INET;
 server_addr.sin_port=htons(port_num);

 bcopy((char *)host->h_addr,(char *)&server_addr.sin_addr.s_addr,host->h_length);
 if(connect(remoteSocekt,
    (struct sockaddr*)&server_addr,
    sizeof(server_addr)) < 0)
 {
    printf("ERROR IN CONNECTING");
    return -1;
 }   
 return remoteSocekt;
} 



int  handle_request(int clientSocketId,ParsedRequest *request,char * tempReq) 
{
 char *buff=(char*)malloc(sizeof(char)*MAX_BYTES);
 char* buf=buff;
 strcpy(buf, "GET ");
 strcat(buf, request->path);
 strcat(buf, " ");
 strcat(buf, request->version);
 strcat(buff,"\r\n");
 size_t len=strlen(buff);

 if(ParsedHeader_set(request,"Connection","close")<0)
    printf("set header key is not working");

 if(ParsedHeader_get(request,"Host")==NULL)
 {
  if(ParsedHeader_set(request,"Host",request->host)<0)  
  printf("set header key is not working");

 }
 if (ParsedRequest_unparse_headers(request, buff + len, (size_t)MAX_BYTES - len) < 0) {
    printf("unparse failed\n");
 }
 int server_port=80;//of the end server
 if(request->port!=NULL)
  server_port=atoi(request->port);
 int remoteSocketId=connectRemoteServer(request->host,server_port);
 if(remoteSocketId<0)
 return -1;
 int bytes_send=send(remoteSocketId,buff,strlen(buff),0);
 bzero(buff,MAX_BYTES);
 bytes_send=recv(remoteSocketId,buff,MAX_BYTES-1,0);
 char * temp_buffer=(char*) malloc(sizeof(char)*MAX_BYTES);
 int temp_buffer_size=MAX_BYTES;
 int temp_buffer_index=0;
 while(bytes_send>0)
 {
  bytes_send=send(clientSocketId,buff,bytes_send,0);
  for(int i=0;i<bytes_send;i++)
{
    temp_buffer[temp_buffer_index]=buff[i];
    temp_buffer_index++;
}
  temp_buffer_size=MAX_BYTES;
  temp_buffer=(char*)realloc(temp_buffer,temp_buffer_size);
  if(bytes_send<0)
  {
   printf("Error in seding data to cliend\n"); 
  } 
  bzero(buff,MAX_BYTES);
  bytes_send=recv(remoteSocketId,buff,MAX_BYTES-1,0);
 }
 temp_buffer[temp_buffer_index]='\0';
 free(buff);
 add_cache_element(temp_buffer,strlen(temp_buffer),tempReq);
 free(temp_buffer);
 close(remoteSocketId);
 return 0;
}


void * thread_fn(void* socket_new)
{
  sem_wait(&seamaphore);
  int p;
  sem_getvalue(&seamaphore,&p);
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
  for(size_t i=0;i<strlen(buffer);i++)
    tempreq[i]=buffer[i];
  tempreq[strlen(buffer)] = '\0';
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
        response[i]=temp->data[pos];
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
   printf("\n===========REQUEST===========\n");
printf("%s\n",buffer);
printf("=============================\n");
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
      }
      else
      sendErrorMessage(socket,500);//proxy server error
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
  sem_getvalue(&seamaphore,&p);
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
    printf("Before pthread_create\n");
pthread_create(&tid[i],NULL,thread_fn,(void*)&Connected_socketId[i]);
printf("After pthread_create\n");
		i++; 
     }
    close(proxy_socketId);									// Close socket
 	return 0;       
}

cache_element *find(char *url)
{
    cache_element *site = NULL;

    int temp_lock_val = pthread_mutex_lock(&_lock);
    printf("Remove cache lock acquired %d\n", temp_lock_val);

    if(head != NULL)
    {
        site = head;

        while(site != NULL)
        {
            if(!strcmp(site->url, url))
            {
                printf("LRU time track before : %ld\n",
                       site->lru_time_track);

                printf("url found\n");

                site->lru_time_track = time(NULL);

                printf("LRU time track after : %ld\n",
                       site->lru_time_track);

                break;   // stop once found
            }

            site = site->next;
        }
    }

    if(site == NULL)
    {
        printf("url not found\n");
    }

    temp_lock_val = pthread_mutex_unlock(&_lock);
    printf("Lock is unlocked %d\n", temp_lock_val);

    return site;
}



int add_cache_element(char* data,int size,char* url)
{
    pthread_mutex_lock(&_lock);

    int element_size = size + 1 + strlen(url) + sizeof(cache_element);

    pthread_mutex_unlock(&_lock);

    while(cache_size + element_size > MAX_SIZE)
    {
        remove_cache_element();
    }

    pthread_mutex_lock(&_lock);

    cache_element *element =
        (cache_element*)malloc(sizeof(cache_element));

    element->data = (char*)malloc(size + 1);
    strcpy(element->data, data);

    element->url = (char*)malloc(strlen(url) + 1);
    strcpy(element->url, url);

    element->lru_time_track = time(NULL);
    element->next = head;
    element->len = size;

    head = element;
    cache_size += element_size;

    pthread_mutex_unlock(&_lock);

    return 1;
}

void remove_cache_element()
{
 cache_element*p;
 cache_element*q;
 cache_element*temp;
 int temp_loc_val=pthread_mutex_lock(&_lock);
 printf("Lock is acquired \n");
 if(head!=NULL)
 {
   for(q=head,p=head,temp=head;q->next!=NULL;q=q->next)
   {
    if(((q->next)->lru_time_track)<(temp->lru_time_track)) 
    {
      temp=q->next;  
      p=q;
    }  
   } 
   if(temp==head)
   head=head->next;
   else
   {
     p->next=temp->next;
   }
   cache_size=cache_size-(temp->len)-sizeof(cache_element)-strlen(temp->url)-1; 
   free(temp->data);
   free(temp->url);
   free(temp);
 }
 temp_loc_val=pthread_mutex_unlock(&_lock);
 printf("remoce cache lock\n");
 return ;
}