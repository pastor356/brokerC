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


int deserialize(char* src, msg_t* dst) {
	if(!dst || !src) {
		printf("deserialize(): bad params\n");
		return(-1);
	}

	char* saveptr = NULL;

	char* tok = strtok_r(src, DELIM, &saveptr);
	if(tok) dst->hsize = strtol(tok, NULL, 10);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) dst->bsize = strtol(tok, NULL, 10);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(dst->header, tok);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(dst->body, tok);

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) dst->flags = strtol(tok, NULL, 10);

	return(dst->bsize + dst->hsize);
}



int serialize(msg_t* src, char* dst) {
	if(!src || !dst) {
		printf("serialize(): bad params\n");
		return(-1);
	}

	ssize_t sersize = snprintf(dst, VBUFSIZ,
				"%d%s%d%s%s%s%s%s%d",
				src -> hsize,
				DELIM,
				src->bsize,
				DELIM,
				src->header,
				DELIM,
				src->body,
				DELIM,
				src->flags);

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



int deserialize_hdr(char* src, msg_t* dst) {
	if(!src || !dst) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	char* saveptr = NULL;
	char* tok = NULL;

	tok = strtok_r(src, DELIM, &saveptr);
	if(tok) dst->hsize = strtol(tok, NULL, 10);
	else dst->hsize = 0;

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(dst->header, tok);
	else memset(dst->header, 0, VBUFSIZ);

	return(0);
}

int deserialize_body(char* src, msg_t* dst) {
	if(!src || !dst) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	char* saveptr = NULL;
	char* tok = NULL;

	tok = strtok_r(src, DELIM, &saveptr);
	if(tok) dst->bsize = strtol(tok, NULL, 10);
	else dst->hsize = 0;

	tok = strtok_r(NULL, DELIM, &saveptr);
	if(tok) strcpy(dst->body, tok);
	else memset(dst->body, 0, VBUFSIZ);

	return(0);
}


int serialize_hdr(msg_t* src, char* dst) {
	if(!src || !dst) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	ssize_t bufsize = snprintf(dst, VBUFSIZ, 
			"%d%s%s%s",
			src->hsize,
			DELIM,
			src->header,
			DELIM);

	if(bufsize >= VBUFSIZ) {
		printf("serbuf overflow in serialize()."
						"no msg serialzed\n");
		return(-2);
	} else if(bufsize < 0) {
		printf("formating error in serialize()\n");
		return(-3);
	}

	return(bufsize);
}




int serialize_body(msg_t* src, char* dst) {
	if(!src || !dst) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	ssize_t bufsize = snprintf(dst, VBUFSIZ, 
			"%d%s%s",
			src->bsize,
			DELIM,
			src->body);

	if(bufsize >= VBUFSIZ) {
		printf("serbuf overflow in serialize()."
						"no msg serialzed\n");
		return(-2);
	} else if(bufsize < 0) {
		printf("formating error in serialize()\n");
		return(-3);
	}

	return(bufsize);
}
















