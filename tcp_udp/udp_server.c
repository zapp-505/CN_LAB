#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

int main()
{
    int client_sock,client_size;
    struct sockaddr_in server_addr, client_addr;
    char server_msg[2000],client_msg[2000];
    
    memset(server_msg,'\0',sizeof(server_msg));
    memset(client_msg,'\0',sizeof(client_msg));
    
    client_sock=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr =  inet_addr("127.0.0.1");
    
    if(bind(client_sock,(struct sockaddr*)&server_addr,sizeof(server_addr))<0)
    {
        printf("error occured\n");
        return -1;
    }
    

    client_size = sizeof(client_addr);
    if(recvfrom(client_sock,client_msg,sizeof(client_msg),0,(struct sockaddr*)&client_addr,&client_size)<0){
        printf("error receive\n");
        return -1;
    }
    
    printf("client connected at ip %s and port %i \n",inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port));
    
    printf("message from client %s",client_msg);
    
    
    strcpy(server_msg,"This is the server");
    
    if(sendto(client_sock,server_msg,sizeof(server_msg),0,(struct sockaddr*)&client_addr,client_size)<0){
        printf("error send");
        return -1;
    }
    
    close(client_sock);
    return 0;
}