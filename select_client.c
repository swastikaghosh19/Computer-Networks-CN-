#include <stdio.h>
#include <sys/types.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <fcntl.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAXDATASIZE 100
#define STDIN 0
#define PORT 8080
#define SERVER_IP "127.0.0.1"

int main()
{
	int fd, numbytes, nval;
	char buf[MAXDATASIZE + 1];

	struct sockaddr_in server;

	if ((fd=socket(AF_INET, SOCK_STREAM, 0))==-1){
		printf("socket() error\n");
		exit(-1);
	}

	server.sin_family = AF_INET;
	server.sin_port = htons(PORT);
	server.sin_addr.s_addr = inet_addr(SERVER_IP);
	bzero(&(server.sin_zero),8);

	if(connect(fd, (struct sockaddr *)&server,sizeof(struct sockaddr))==-1){
		printf("connect() error\n");
		exit(-1);
	}

	static char buf1[1000];

	fd_set rset,master,wset;
	struct timeval timeout;

	FD_ZERO(&rset);
	FD_ZERO(&master);

	FD_SET(fd,&master);
	FD_SET(STDIN,&master);

	do
	{
		rset=master;

		timeout.tv_sec=100;
		timeout.tv_usec=0;

		nval=select(fd+1,&rset,NULL,NULL,&timeout);

		if(FD_ISSET(fd,&rset))
		{
			numbytes=recv(fd,buf,MAXDATASIZE,0);

			if(numbytes > 0)
			{
				buf[numbytes]='\0';
				printf("Server Message: %s\n",buf);
			}
		}

		if(FD_ISSET(STDIN,&rset))
		{
			fgets(buf1,1000,stdin);
			send(fd,buf1,strlen(buf1),0);
		}

	}while(strncmp(buf,"exit",4)!=0);

	close(fd);

	return 0;
}
