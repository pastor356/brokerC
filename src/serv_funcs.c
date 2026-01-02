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

	int poll_timeout = -1;
	int poll_retval = 0;
	char buf[VBUFSIZ];
	ssize_t nbytesrcv, nbytessnd;
	int idx_to_pop = -1;
	fdarr_t* copy_fdarr = NULL;


	tinfo_t* self_topic = (tinfo_t*) arg; 
	init_fdarr(&copy_fdarr, 10);


	while(quitflag != 1) {

		pthread_rwlock_rdlock(&self_topic->m);

		if(copy_arr(self_topic->prod_fdarr, copy_fdarr) < 0) {
			printf("%s: copy_arr() failed\n", __func__);
		}
		
		pthread_rwlock_unlock(&self_topic->m);

		if((poll_retval = poll(copy_fdarr->fdarr, copy_fdarr->sz, poll_timeout)) < 0) {
			perror("poll() in thr_func:");
			if(errno == EINTR) break;
			
		} else if(poll_retval == 0) { // timeout
			printf("%s: poll() timeout reached\n", __func__);
			continue;

		} else if(poll_retval > 0) {

			if(copy_fdarr->fdarr[0].revents & (POLLIN | POLLHUP)) {
				read(copy_fdarr->fdarr[0].fd, buf, 2);
				break;
			}


			for(size_t i = 0; i < copy_fdarr->sz; ++i) {

				if(copy_fdarr->fdarr[i].revents & (POLLIN | POLLHUP)) {
					
					// RECEIVE MSG
					nbytesrcv = recvn(copy_fdarr->fdarr[i].fd, buf, VBUFSIZ, 0);
					if(nbytesrcv < 0) {
						perror("recv() in thr_func()");
						if(errno == EINTR) break;

					} else if(nbytesrcv == 0) { // empty msg => client disconnected
						printf("client %d sent empty msg\n",
								copy_fdarr->fdarr[i].fd);

						// remove client from array
						pthread_rwlock_wrlock(&self_topic->m);

						if((idx_to_pop = find_fd(self_topic->prod_fdarr, 
										copy_fdarr->fdarr[i].fd)) < 0) {
							printf("%s: find_fd() failed (or fd not found)\n", __func__);
						}


						swap_back(self_topic->prod_fdarr, idx_to_pop);
						pop_backp(self_topic->prod_fdarr, NULL);

						pthread_rwlock_unlock(&self_topic->m);

					} else {
						printf("\ngot a msg [%s]\n\n", buf); // DELETE THIS


						// SEND RECEIVED MSG
						pthread_rwlock_rdlock(&self_topic->m);

						if(copy_arr(self_topic->fdarr, copy_fdarr) < 0) {
							printf("%s: copy_fdarr() failed\n", __func__);
						}

						pthread_rwlock_unlock(&self_topic->m);

						for(size_t i = 0; i < copy_fdarr->sz; ++i) {
							nbytessnd = sendn(copy_fdarr->fdarr[i].fd, buf, nbytesrcv, 0);
							if(nbytessnd < -1) {
								perror("send() failed in thr_func()");
							}
						}

						memset(buf, 0, VBUFSIZ);
					}
				}

			} // for(size_t i = 0; i < copy_fdarr->sz; ++i) 
			
		} // if(poll_retval > 0)

	} // while(quitflag != 1)
	
	printf("thread is closing\n");

	destroy_fdarr(copy_fdarr);

	pthread_exit((void*)NULL);
}





ssize_t recvn(int fd, void* ptr, size_t n, int flag) {
	size_t nleft;
	ssize_t nread;
	
	nleft = n;
	while(nleft > 0) {
		if((nread = recv(fd, ptr, nleft, flag)) < 0) {
			if(nleft == n) return(-1);
			else break;
		} else if(nread == 0) {
			break;
		}
		nleft -= nread;
		ptr += nread;
	}
	
	return(n-nleft);
}


ssize_t sendn(int fd, void* ptr, size_t n, int flag) {
	size_t nleft;
	ssize_t nwritten;
	
	nleft = n;
	
	while(nleft > 0) {
		if((nwritten = send(fd, ptr, nleft, flag)) < 0) {
			if(nleft == n) return(-1);
			else break;
		} else if(nwritten == 0) {
			break;
		}
		nleft -= nwritten;
		ptr += nwritten;
	}
	
	return(n - nleft);
}

