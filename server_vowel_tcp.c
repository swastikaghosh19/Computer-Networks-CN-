#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MYPORT 3490

int main()
{
    int sockfd, a;
    struct sockaddr_in my_addr;

    sockfd = socket(PF_INET, SOCK_STREAM, 0);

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

    listen(sockfd, 5);

    a = accept(sockfd, NULL, NULL);

    char name[100];
    char vowels[100];
    int j = 0;

    recv(a, name, sizeof(name), 0);

    printf("Name entered by client: %s\n", name);

    for (int i = 0; name[i] != '\0'; i++)
    {
        if (name[i] == 'a' || name[i] == 'e' ||
            name[i] == 'i' || name[i] == 'o' ||
            name[i] == 'u' || name[i] == 'A' ||
            name[i] == 'E' || name[i] == 'I' ||
            name[i] == 'O' || name[i] == 'U')
        {
            vowels[j] = name[i];
            j++;
        }
    }

    vowels[j] = '\0';

    send(a, vowels, sizeof(vowels), 0);

    close(a);
    close(sockfd);

    return 0;
}
