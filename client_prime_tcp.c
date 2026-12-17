#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MYPORT 3490

int main()
{
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(PF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(MYPORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    int c = connect(sockfd, (struct sockaddr *)&serv_addr,
                    sizeof(struct sockaddr));

    if (c == -1)
    {
        printf("Connection failed.\n");
        return -1;
    }

    int n;

    printf("Enter a number: ");
    scanf("%d", &n);

    send(sockfd, &n, sizeof(n), 0);

    char result[20];

    recv(sockfd, result, sizeof(result), 0);

    printf("Server: %s\n", result);

    close(sockfd);

    return 0;
}
