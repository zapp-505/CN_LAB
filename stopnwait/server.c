#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int server_sock, client_sock, n;
    struct sockaddr_in server_addr;
    char client_msg[1024];
    int ack_flag; 

    server_sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server_sock, 
         (struct sockaddr*)&server_addr, 
         sizeof(server_addr));
         
    listen(server_sock, 1);
    printf("Server listening (8080)...\n");
    
    client_sock = accept(server_sock, NULL, NULL);

    while(1) {
        memset(client_msg, 0, sizeof(client_msg));
        n = recv(client_sock, client_msg, 
                 sizeof(client_msg), 0);
                 
        if(n <= 0) break;//i.e if exited or if error
        
        printf("\nReceived Frame: %s\n", client_msg);
        
        // Manual User Input for ACK/NACK
        printf("Send ACK? (1=Yes, 0=NACK): ");
        scanf("%d", &ack_flag);
        
        send(client_sock, &ack_flag, 
             sizeof(ack_flag), 0);
    }
    
    close(client_sock);
    close(server_sock);
    return 0;
}