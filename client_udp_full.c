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
    int sockfd;
    struct sockaddr_in serv_addr;
    socklen_t len = sizeof(serv_addr);

    sockfd = socket(PF_INET, SOCK_DGRAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(MYPORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    memset(&(serv_addr.sin_zero), '\0', 8);

    char msg[] = "Hii , good morning......";

    int s = sendto(sockfd, msg, sizeof(msg), 0,
                   (struct sockaddr *)&serv_addr, len);

  

    char buffer[100];

    int r = recvfrom(sockfd, buffer, sizeof(buffer), 0,
                     NULL, NULL);
        printf("Message from server: %s\n", buffer);
    

    close(sockfd);

    return 0;
}
