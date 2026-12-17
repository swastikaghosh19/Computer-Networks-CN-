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

    sockfd = socket(PF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(MYPORT);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    

    int c = connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(struct sockaddr));
    
    if (c == -1)
    {
        printf("Connection failed.\n");
        return -1;
    }
    else
    {
        printf("Connection successful.\n");
    }

    char buffer[100];

    int r = recv(sockfd, buffer, sizeof(buffer), 0);

      printf("Message from server: %s\n", buffer);
    

    char msg[] = "Hello Server, I am Swastika. I am fine how r you?? had breakfast?";

    int s = send(sockfd, msg, sizeof(msg), 0);

 

    close(sockfd);

    return 0;
}
