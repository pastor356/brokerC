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
 

void* thr_func(void* arg) {
	if(!arg) {
		printf("%s: bad params\n", __func__);
		pthread_exit(NULL);
	}

	int retval = 42;
	int poll_timeout = 1000;
	tinfo_t* self_topic = (tinfo_t*) arg; 

	pthread_mutex_lock(&self_topic->m);
	poll(self_topic->fdarr->prod_fdarr, self_topic->prod_fdarr->sz, poll_timeout);

	for(size_t i = 0; i < self_topic->fdarr->sz; ++i) {
		if(self_topic->prod_fdarr->fdarr[i].revents & POLLIN) break;



	







	pthread_exit((void*)retval);
}

