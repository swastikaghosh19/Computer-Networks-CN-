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
    struct sockaddr_in my_addr, client_addr;
    socklen_t len = sizeof(client_addr);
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

    int n;

    recvfrom(sockfd, &n, sizeof(n), 0,
             (struct sockaddr *)&client_addr, &len);

    printf("The number entered by client is: %d\n", n);

    int count = 0;

    for (int i = 1; i <= n; i++)
    {
        if (n % i == 0)
            count++;
    }

    char result[20];

    if (count == 2)
        sprintf(result, "Bheryyy Goodd,Prime");
    else
        sprintf(result, "Not Prime");

    sendto(sockfd, result, sizeof(result), 0,
           (struct sockaddr *)&client_addr, len);

           
    close(sockfd);

    return 0;
}
