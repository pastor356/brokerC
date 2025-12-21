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
	char buf[VBUFSIZ];
	ssize_t nbytesrcv, nbytessnd;

	tinfo_t* self_topic = (tinfo_t*) arg; 


	while(quitflag != 1) {

		pthread_rwlock_rdlock(&self_topic->m);

		if((poll_retval = poll(self_topic->prod_fdarr->fdarr, 
						self_topic->prod_fdarr->sz, poll_timeout)) < 0) {
			perror("poll() in thr_func");
			if(errno == EINTR) break;

		} else if(poll_retval > 0) {

			for(i = 0; i < self_topic->fdarr->sz; ++i) {
				if(self_topic->prod_fdarr->fdarr[i].revents & POLLIN) {

					//receive msg from producer and send to every consumer
					if((nbytesrcv = recv(self_topic->prod_fdarr->fdarr[i].fd,
								   buf, VBUFSIZ, 0)) < 0) {
						perror("recv() in thr_func failed");
					}

					for(size_t i = 0; i < self_topic->fdarr->sz; ++i) {
						if((nbytessnd = send(self_topic->fdarr->fdarr[i].fd, 
										buf, nbytesrcv, 0)) < 0) {
							perror("send() in thr_func failed");
						}

					}
				} else if(self_topic->prod_fdarr->fdarr[i].revents & POLLHUP) {
					// remove producer from array:
					pthread_rwlock_unlock(&self_topic->m);
					pthread_rwlock_wrlock(&self_topic->m);

					swap_back(self_topic->prod_fdarr, i);
					pop_backp(self_topic->prod_fdarr, NULL);
					
					pthread_rwlock_unlock(&self_topic->m);
					pthread_rwlock_rdlock(&self_topic->m);
				}
			}

		} else if(poll_retval == 0) {
			printf("poll() timeout reached\n");
		}

	} // while(quitflag != 1)


	pthread_exit((void*)retval);
}

