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
	int poll_retval = 0;
	int i = 0;

	tinfo_t* self_topic = (tinfo_t*) arg; 


	while(quitflag != 1) {

		pthread_mutex_lock(&self_topic->m);
		if((poll_retval = poll(self_topic->fdarr->prod_fdarr, 
						self_topic->prod_fdarr->sz, poll_timeout)) < 0) {
			perror("poll() in thr_func");
			if(errno == EINTR) break;

		} else if(poll_retval > 0) {

			for(i = 0; i < self_topic->fdarr->sz; ++i) {
				if(self_topic->prod_fdarr->fdarr[i].revents & POLLIN) {
					break;
				} else if(self_topic->prod_fdarr->fdarr[i].revents & POLLHUP) {
					swap_back(self_topic->prod_fdarr, i);
					pop_backp(self_topic->prod_fdarr, NULL);
				}
			}

		} else if(poll_retval == 0) {
			printf("poll() timeout reached\n");
		}

		







	







	pthread_exit((void*)retval);
}

