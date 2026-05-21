#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include<unistd.h>

int main()
{
    int client_sock,server_size;
    struct sockaddr_in server_addr, client_addr;
    char server_msg[2000],client_msg[2000];
    
    memset(server_msg,'\0',sizeof(server_msg));
    memset(client_msg,'\0',sizeof(client_msg));
    
    client_sock=socket(AF_INET,SOCK_DGRAM,IPPROTO_UDP);
    
    server_addr.sin_family = AF_INET;    
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    server_size = sizeof(server_addr);
    printf("Enter message for server\n");
    fgets(client_msg,sizeof(client_msg),stdin);
    sendto(client_sock,client_msg,sizeof(client_msg),0,(struct sockaddr*)&server_addr,server_size);
    
    recvfrom(client_sock,server_msg,sizeof(server_msg),0,(struct sockaddr*)&server_addr,&server_size);
    
    printf("%s",server_msg);
    
    
    close(client_sock);
    return 0;
}