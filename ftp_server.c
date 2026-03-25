#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <fcntl.h>

int main(){
	
	struct sockaddr_in clientaddr,serveraddr;
	int serversock,newserversock,clientsize,n,f,rc;
	char filename[100],filedata[300];
	
	fflush(stdin);
	
	serversock = socket(AF_INET,SOCK_STREAM,0);
	if (serversock<0) {
		printf("Socket creation failed..\n");
		return -1;
		
	}
	//Initialize Server Address
    //Clears garbage values equivalent to memset 
	bzero((char*)&serveraddr, sizeof(serveraddr));
	memset(&serveraddr, 0, sizeof(serveraddr));
    
	serveraddr.sin_family = AF_INET;
	serveraddr.sin_port = htons(2000);
	serveraddr.sin_addr.s_addr = inet_addr("127.0.0.1");
	
	bind(serversock, (struct sockaddr*)&serveraddr, sizeof(serveraddr));
	
	listen(serversock,5);
	
	while(1){
	
		clientsize = sizeof(clientaddr);
		newserversock = accept(serversock,(struct sockaddr*)&clientaddr,&clientsize);
		
		read(newserversock,filename,100);
		filename[n] = '\0';
		
		printf("Filename: %s\n",filename);
		
		f=open(filename,O_RDWR);
		
		n=read(f,filedata,300);
		
		printf("Content of file : %s\n",filedata);
		
		write(newserversock,filedata,n);
	}
	
	close(serversock);
	close(newserversock);
	
}