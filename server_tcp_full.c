#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MYPORT 3490

int main()
{
    int sockfd, newfd;
    struct sockaddr_in my_addr;

    sockfd = socket(PF_INET, SOCK_STREAM, 0);

    my_addr.sin_family = AF_INET;
    my_addr.sin_port = htons(MYPORT);
    my_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    memset(&(my_addr.sin_zero), '\0', 8);

    int b = bind(sockfd, (struct sockaddr *)&my_addr, sizeof(struct sockaddr));

    if (b == -1)
    {
        printf("Bind failed.\n");
        return -1;
    }
    else
    {
        printf("Bind successful.\n");
    }

    int l = listen(sockfd, 5);

    if (l == -1)
    {
        printf("Listen failed.\n");
        return -1;
    }
    else
    {
        printf("Listening...\n");
    }

    int a = accept(sockfd, NULL, NULL);

    if (a == -1)
    {
        printf("Accept failed.\n");
        return -1;
    }
    else
    {
        printf("Client connected successfully.\n");
    }

    char msg[] = "Hello Swastika, how are you?";

    int s = send(a, msg, sizeof(msg), 0);

    

    char buffer[100];

    int r = recv(a, msg, sizeof(buffer), 0);

         printf("Message from client: %s\n", buffer);
    

    close(a);
    close(sockfd);

    return 0;
}
