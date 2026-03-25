#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>
#include <unistd.h>

int main()
{
    int socket_desc;
    struct sockaddr_in server_addr,client_addr;
    char servermsg[2000],clientmsg[2000];

    memset(servermsg,'\0',sizeof(servermsg));
    memset(clientmsg,'\0',sizeof(clientmsg));

    socket_desc = socket(AF_INET,SOCK_STREAM,0);

    printf("Socket connected successfully");

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(socket_desc,(struct sockaddr*)&server_addr,sizeof(server_addr));

    printf("connected with server successfully");

    printf("Enter client message:\n");
    scanf("%s",clientmsg);

    if(send(socket_desc,clientmsg,strlen(clientmsg),0)<0)
    {
        printf("unable to send");
        return -1;
    }

    if(recv(socket_desc,servermsg,sizeof(servermsg),0)<0)
    {
        printf("unable to receive");
        return -1;
    }

    printf("Servers response: %s\n",servermsg);

    close(socket_desc);
    return 0;
}