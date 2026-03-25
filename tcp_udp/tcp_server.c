#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include <unistd.h>

int main()
{
    int socket_desc, client_sock, clientsize;
    struct sockaddr_in client_addr,server_addr;
    char servermsg[2000],clientmsg[2000];

    memset(servermsg,'\0',sizeof(servermsg));
    memset(clientmsg,'\0',sizeof(clientmsg));

    socket_desc = socket(AF_INET,SOCK_STREAM,0);

    printf("socket created successfully");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    bind(socket_desc,(struct sockaddr*)&server_addr,sizeof(server_addr));

    printf("Binding done successfully");

    listen(socket_desc,1);

    printf("listening for incoming connections");
    //Waits until a client connects
    //Creates new socket (client_sock)
    clientsize = sizeof(client_addr);
    client_sock = accept(socket_desc,(struct sockaddr*)&client_addr,&clientsize);

    printf("client connected at ip %s and port %i",inet_ntoa(client_addr.sin_addr),ntohs(client_addr.sin_port));

    if(recv(client_sock,clientmsg,sizeof(clientmsg),0)<0)
    {
        printf("Couldnt receive");
        return -1;
    }
    printf("msg from client: %s",clientmsg);

    strcpy(servermsg,"this is the servers message");

    if(send(client_sock,servermsg,strlen(servermsg),0)<0)
    {
        printf("Couldnt send\n");
        return -1;
    }

    close(client_sock);
    close(socket_desc);
    return 0;
}