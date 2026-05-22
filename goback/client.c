#include <stdio.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

int main() {
    int sock;
    struct sockaddr_in server_addr;
    struct timeval tv;
    
    int nframes, window;
    int base = 1, next_seq = 1, ack;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = 
        inet_addr("127.0.0.1");
    
    // 15 seconds to allow manual typing
    tv.tv_sec = 15; tv.tv_usec = 0;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, 
               &tv, sizeof(tv));
    
    if(connect(sock, 
               (struct sockaddr*)&server_addr, 
               sizeof(server_addr)) < 0) {
        return -1;
    }

    printf("Enter number of frames: ");
    scanf("%d", &nframes);
    
    printf("Enter window size: ");
    scanf("%d", &window);

    while(base <= nframes) {
        while(next_seq < base + window && 
              next_seq <= nframes) {
              
            send(sock, &next_seq, 
                 sizeof(next_seq), 0);
                 
            printf("Sent frame %d\n", next_seq);
            next_seq++;
        }
        
        if(recv(sock, &ack, sizeof(ack), 0) > 0) {
            printf("Recv cum. ACK %d\n", ack);
            base = ack + 1; 
        } else {
            printf("Timeout! Resend from %d\n", 
                   base);
            next_seq = base; 
        }
    }
    printf("All frames sent!\n");
    close(sock);
    return 0;
}