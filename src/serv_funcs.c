#include "header.h"


int init_serv(const char* path) {
	int fd, slen, err;
	struct sockaddr_un un;

	if(!path) {
		printf("init_serv(): bad param\n");
		err = -1;
		return(err);
	}

	if((fd = socket(AF_UNIX, SOCK_STREAM, 0)) < 0) {
		perror("socket()");
		err = -2;
	}

	memset(&un, 0, sizeof(un));
	unlink(path);
	un.sun_family = AF_UNIX;
	strcpy(un.sun_path, path);
	slen = offsetof(struct sockaddr_un, sun_path) + strlen(un.sun_path) + 1;

	if(bind(fd, (struct sockaddr*)&un, slen) < 0) {
		perror("bind() in init_serv()");
		err = -3;
	}

	return(fd);
}
 
