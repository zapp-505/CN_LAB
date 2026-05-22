#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/time.h>

int main() {

    int sock, next_seq = 1;
    struct sockaddr_in server_addr;
    struct timeval tv;

    int nframes, window, base = 1;
    int ack, i;
    int acked[100] = {0};

    // Create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if(sock < 0) {
        printf("Socket creation failed\n");
        return -1;
    }

    // Clear structure
    memset(&server_addr, 0, sizeof(server_addr));

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Timeout = 15 sec
    tv.tv_sec = 15;
    tv.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET,
               SO_RCVTIMEO,
               &tv, sizeof(tv));

    // Connect
    if(connect(sock,
               (struct sockaddr*)&server_addr,
               sizeof(server_addr)) < 0) {

        printf("Connection failed\n");
        return -1;
    }

    printf("Enter number of frames: ");
    scanf("%d", &nframes);

    printf("Enter window size: ");
    scanf("%d", &window);

    while(base <= nframes) {

        // Send new frames inside window
        while(next_seq < base + window &&
              next_seq <= nframes) {

            send(sock, &next_seq,
                 sizeof(next_seq), 0);

            printf("Sent frame %d\n", next_seq);

            next_seq++;
        }

        // Receive ACK
        if(recv(sock, &ack,
                sizeof(ack), 0) > 0) {

            printf("Received ACK %d\n", ack);

            acked[ack] = 1;

            // Slide window
            while(acked[base] == 1) {
                base++;
            }
        }

        // Timeout occurred
        else {

            printf("\nTimeout! Selectively resending missing frames.\n");

            for(i = base; i < next_seq; i++) {

                if(acked[i] == 0) {

                    send(sock, &i,
                         sizeof(i), 0);

                    printf("Resent frame %d\n", i);
                }
            }
        }
    }

    printf("\nAll frames sent successfully!\n");

    close(sock);

    return 0;
}