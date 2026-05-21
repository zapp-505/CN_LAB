#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

int main() {
    int sock, frames_to_send;
    struct sockaddr_in server_addr;
    struct timeval tv;
    char frame[1024];
    int ack_flag;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = 
        inet_addr("127.0.0.1");

    // 15-second timeout so user has time to type
    tv.tv_sec = 15; 
    tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, 
               &tv, sizeof(tv));

    if(connect(sock, 
               (struct sockaddr*)&server_addr, 
               sizeof(server_addr)) < 0) {
        printf("Connection failed!\n");
        return -1;
    }

    printf("Enter number of frames: ");
    scanf("%d", &frames_to_send);

    while(frames_to_send > 0) {
        printf("Enter frame message: ");
        scanf("%s", frame);

        while(1) {
            send(sock, frame, strlen(frame), 0);
            printf("Frame sent. Waiting...\n");

            if(recv(sock, &ack_flag, 
                    sizeof(ack_flag), 0) > 0) {
                    
                if(ack_flag == 1) {
                    printf("Server Acked!\n\n");
                    frames_to_send--;
                    break;
                } else {
                    printf("Server NACK! Resending...\n");
                }
            } else {
                printf("Timeout! Resending...\n");
            }
        }
    }
    close(sock);
    return 0;
}