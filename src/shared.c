#include "header.h"

volatile sig_atomic_t quitflag = 0;

int init_msg(msg_t* msg, int del) {
	if(!msg) {
		printf("init_msg(): bad params\n");
		return(-1);
	}

	if(del == 1) {
		if(msg->header != NULL) free(msg->header);
		if(msg->body != NULL) free(msg->body);
		msg->header = NULL;
		msg->body = NULL;
		msg->bsize = 0;
		msg->hsize = 0;
		msg->flags = 0;
		return(1);
	}

	msg->header = (char*) malloc(VBUFSIZ);
	msg->body = (char*) malloc(VBUFSIZ);

	if(msg->header == NULL || msg->body == NULL) {
		perror("malloc() in init_msg()");
		return(-2);
	}

	msg->hsize = 0;
	msg->bsize = 0;
	msg->flags = 0;

	return(0);
}


int set_sigact(int signo, void(*sig_h)(int), sigset_t* set) {
	struct sigaction act;
	sigset_t blockset;
	sigfillset(&blockset);
	sigdelset(set, signo);

	if(sigprocmask(SIG_SETMASK, set, NULL) != 0) {
		perror("sigprocmask() in set_sigact()");
		return(-1);
	}

	act.sa_handler = sig_h;
	act.sa_mask = blockset;
	act.sa_flags = 0;

	if(sigaction(signo, &act, NULL) != 0) {
		perror("sigaction() in set_sigact()");
		return(-2);
	}

	return(0);
}


void sigint(int signo) {
	if(signo == SIGINT) quitflag = 1;
}
	

int init_tinfo(tinfo_t* topic, const char* topicname) {
	if(!topic) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(init_fdarr(&(topic->fdarr), 10) < 0) {
		printf("init_tinfo(): init_arr() failed\n");
		return(-1);
	}

	if(init_fdarr(&(topic->prod_fdarr), 10) < 0) {
		printf("init_tinfo(): init_arr() failed\n");
		return(-1);
	}
	
	topic->topic_name = (char*) malloc(VBUFSIZ);
	if(!topic->topic_name) {
		printf("%s: malloc() failed\n", __func__);
		return(-1);
	}

	pthread_mutex_init(&topic->m, NULL);
	strcpy(topic->topic_name, topicname);

	return(0);
}

int set_topicname_tinfo(tinfo_t* topic, const char* topicname) { 
	if(!topic && !topicname) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(topic->topic_name) 
		strcpy(topic->topic_name, topicname);

	return(0);
}




int destroy_tinfo(tinfo_t* topic) {
	if(!topic) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	destroy_fdarr(&(topic->fdarr));
	destroy_fdarr(&(topic->prod_fdarr));
	pthread_mutex_destroy(&topic->m);

	if(topic->topic_name != NULL)
		free(topic->topic_name);

	return(0);
}


int deserialize(char* serbuf, msg_t* msg) {
	if(!msg || !serbuf) {
		printf("deserialize(): bad params\n");
		return(-1);
	}

	char* saveptr = NULL;

	char* tok = strtok_r(serbuf, DELIM, &saveptr);
	if(tok) msg->hsize = strtol(tok, NULL, 10);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) msg->bsize = strtol(tok, NULL, 10);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(msg->header, tok);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(msg->body, tok);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) msg->flags = strtol(tok, NULL, 10);

	return(msg->bsize + msg->hsize);
}



int serialize(msg_t* msg, char* serbuf) {
	if(!msg || !serbuf) {
		printf("serialize(): bad params\n");
		return(-1);
	}

	ssize_t sersize = snprintf(serbuf, VBUFSIZ,
				"%d%s%d%s%s%s%s%s%d",
				msg -> hsize,
				DELIM,
				msg->bsize,
				DELIM,
				msg->header,
				DELIM,
				msg->body,
				DELIM,
				msg->flags);

	if(sersize >= VBUFSIZ) {
		printf("serbuf overflow in serialize()."
						"no msg serialzed\n");
		return(-2);
	} else if(sersize < 0) {
		printf("formating error in serialize()\n");
		return(-3);
	}

	return(sersize);
}

