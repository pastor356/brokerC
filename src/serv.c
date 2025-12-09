#include "header.h"
#include "fdarr.h"

int main(void) {
	int fd, cfd;
	sigset_t set;
	pthread_attr_t attr;
	msg_t newclient_info;

	pthread_attr_init(&attr, PTHREAD_CREATE_JOINABLE);
	sigemptyset(&set);

	if(set_sigact(SIGINT, sigint, &set) < 0) {
		printf("%s: set_sigact() failed\n", __FILE__);
	}

	if((fd = init_serv(SERVSOCK)) < 0) {
		printf("%s: init_serv() failed\n", __FILE__);
	}

	if(init_msg(&newclient_info) < 0) {
		printf("%s: init_msg() failed\n", __FILE__);
	}

	if(listen(fd, QLEN) < 0) {
		perror("listen() in serv.c");
	}

	while(quitflag != 1) {
		if((cfd = accept(fd, NULL, NULL)) < 0) {
			perror("accept() in serv.c");
		}





	} // while(quitflag != 1) 

	pthread_attr_destroy(&attr);


	exit(EXIT_SUCCESS);
}




