#include "msg.h"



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
