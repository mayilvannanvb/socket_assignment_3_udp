#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[1024];
    char message[] = "Networking Lab";

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    if (sockfd < 0) {
        printf("Socket creation failed\n");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8082);

    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    sendto(sockfd, message, strlen(message), 0,
           (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("Sent: %s\n", message);

    memset(buffer, 0, sizeof(buffer));

    recvfrom(sockfd, buffer, sizeof(buffer), 0, NULL, NULL);

    printf("Received: %s\n", buffer);

    close(sockfd);

    return 0;
}
