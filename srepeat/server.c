#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

int main() {

    int sock, client_sock;
    struct sockaddr_in server_addr;

    int frame, choice;

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock < 0) {
        printf("Socket creation failed\n");
        return -1;
    }

    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind
    bind(sock,
         (struct sockaddr*)&server_addr,
         sizeof(server_addr));

    // Listen
    listen(sock, 1);

    printf("Selective Repeat Server running on port 8080...\n");

    // Accept connection
    client_sock = accept(sock, NULL, NULL);

    while(recv(client_sock,
               &frame,
               sizeof(frame), 0) > 0) {

        printf("\nReceived frame %d\n", frame);

        printf("Send ACK? (1 = Yes, 0 = Drop): ");
        scanf("%d", &choice);

        if(choice == 1) {

            send(client_sock,
                 &frame,
                 sizeof(frame), 0);

            printf("ACK %d sent\n", frame);
        }

        else {

            printf("ACK dropped for frame %d\n", frame);
        }
    }

    close(client_sock);
    close(sock);

    return 0;
}