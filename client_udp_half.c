#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MYPORT 3491

int main()
{
    int sockfd;
    struct sockaddr_in my_addr;

    sockfd = socket(PF_INET, SOCK_DGRAM, 0);

    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(MYPORT);
    my_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int b = bind(sockfd, (struct sockaddr *)&my_addr,
                 sizeof(struct sockaddr));

    if (b == -1)
    {
        printf("Bind failed.\n");
        return -1;
    }

    char buffer[100];

    int r = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                     NULL, NULL);

    printf("Server: %s\n", buffer);

    close(sockfd);

    return 0;
}