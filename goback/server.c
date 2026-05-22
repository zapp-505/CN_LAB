#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {
    int sock, client_sock;
    struct sockaddr_in server_addr;
    int expected = 1, frame, ack_to_send, choice;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&server_addr, 
         sizeof(server_addr));
         
    listen(sock, 1);
    printf("GBN Server on 8080...\n");
    
    client_sock = accept(sock, NULL, NULL);

    while(recv(client_sock, &frame, 
               sizeof(frame), 0) > 0) {
               
        if(frame == expected) {
            printf("\nIn-order frame %d recv.\n", frame);
            printf("Send ACK? (1=Yes, 0=Drop): ");
            scanf("%d", &choice);
            
            if(choice == 1) {
                ack_to_send = expected;
                send(client_sock, &ack_to_send, 
                     sizeof(ack_to_send), 0);
                expected++;
            } else {
                printf("Simulating drop...\n");
                ack_to_send = expected - 1; 
                send(client_sock, &ack_to_send, 
                     sizeof(ack_to_send), 0); 
            }
        } else {
            printf("\nOut-of-order %d! Exp %d\n", 
                   frame, expected);
                   
            ack_to_send = expected - 1; 
            send(client_sock, &ack_to_send, 
                 sizeof(ack_to_send), 0); 
        }
    }
    close(client_sock);
    close(sock);
    return 0;
}