#include<stdio.h>
#include<string.h>
#include<sys/socket.h>
#include<arpa/inet.h>

int main()
{
    int socket_desc;
    struct sockaddr_in client_addr,server_addr;
    char servermsg[2000],clientmsg[2000];

    memset(servermsg,'\0',sizeof(servermsg));
    memset(clientmsg,'\0',sizeof(clientmsg));

    socket_desc = socket(A)
}