#include "header.h"
#include "./test_h/test.h"

pthread_mutex_t m = PTHREAD_MUTEX_INITIALIZER;
int thread_no = 0;
pthread_attr_t attr;

void* prod_func(void* arg) {
	int thread = 0;
	struct sockaddr_un sun;
	size_t slen;
	msg_t msg;

	pthread_mutex_lock(&m);
	thread = thread_no++;
	pthread_mutex_unlock(&m);

	char self_sock[VBUFSIZ];
	snprintf(self_sock, VBUFSIZ, "./loadtest/client%d.sock", thread);

	int self_fd = init_client(self_sock, SERVSOCK, &sun, &slen);
	init_msg(&msg, 0);


	char topic[VBUFSIZ];
	snprintf(topic, VBUFSIZ, "topic%d", thread);

	size_t cons_len = 10;
	pthread_t cons[cons_len];
	for(size_t i = 0; i < 10; ++i) {
		// every prod creates conss for himself
		// thread passed to cons_func() is topic_no
		pthread_create(&cons[i], &attr, cons_func, &thread); 
	}

	cinfo_t *client = create_cinfo();
	init_cinfo(client, topic, 1);

	char introduce_buf[VBUFSIZ];
	size_t sersize = serialize_cinfo(client, VBUFSIZ, introduce_buf);

	connect(self_fd, (struct sockaddr*) &sun, slen);

	if(send(self_fd, introduce_buf, sersize, 0) < 0) goto exit;

	
	char hdrbuf[VBUFSIZ];
	msg.hsize = snprintf(hdrbuf, VBUFSIZ, "%s%s%s%d", topic, HDRDELIM, "cli", thread);
	strcpy(msg.header, hdrbuf);

	size_t nmsg = 50;
	char bodybuf[VBUFSIZ];
	memset(bodybuf, 0, VBUFSIZ);
	char serbuf[VBUFSIZ];

	for(size_t i = 0; i < nmsg; ++i) {
		msg.bsize = snprintf(bodybuf, VBUFSIZ, "msg no %ld", i);
		strcpy(bodybuf, msg.body);

		serialize(&msg, serbuf, VBUFSIZ);
		
		send(self_fd, serbuf, VBUFSIZ, 0);

		memset(bodybuf, 0, VBUFSIZ);
		memset(serbuf, 0, VBUFSIZ);
	}

	goto exit;

exit:
	for(size_t i = 0; i < 10; ++i) {
		printf("prod_func(): joining cons's threads: %d\n", i);
		pthread_join(cons[i], NULL);
	}

	perror("prod_func():");
	destroy_cinfo(client);
	init_msg(&msg, 1);
	pthread_exit(NULL);
}


void* cons_func(void* arg) {
	int topic_no = *(int*) arg;
	int thread = 0;
	struct sockaddr_un sun;
	ssize_t slen;
	msg_t msg;

	char topic[VBUFSIZ];
	snprintf(topic, VBUFSIZ, "topic%d", topic_no);

	pthread_mutex_lock(&m);
	thread = thread_no++;
	pthread_mutex_unlock(&m);

	char self_sock[VBUFSIZ];
	snprintf(self_sock, VBUFSIZ, "./loadtest/client%d.sock", thread);

	int self_fd = init_client(self_sock, SERVSOCK, &sun, &slen);
	init_msg(&msg, 0);

	cinfo_t *client = create_cinfo();
	init_cinfo(client, topic, 0);

	char introduce_buf[VBUFSIZ];
	size_t sersize = serialize_cinfo(client, VBUFSIZ, introduce_buf);

	connect(self_fd, (struct sockaddr*) &sun, slen);

	send(self_fd, introduce_buf, sersize, 0);

	char recvbuf[VBUFSIZ];
	ssize_t nbytesrcv = 0;
	size_t nmsg = 50;
	for(size_t i = 0; i < nmsg; ++i) {
		memset(recvbuf, 0, VBUFSIZ);
		nbytesrcv = recv(self_fd, recvbuf, VBUFSIZ, 0);

		deserialize(recvbuf, &msg);

		print_msgt(&msg);

	}

	goto exit;

exit:
	init_msg(&msg, 1);
	destroy_cinfo(client);
	pthread_exit(NULL);
}




void test_serv_loadtest(void) {
	size_t cons_len = 10;
	size_t prod_len = 5;

	pthread_t cons_arr[cons_len];
	pthread_t prod_arr[prod_len];

	pthread_attr_init(&attr);
	pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);
	pthread_mutex_init(&m, NULL);

	for(size_t i = 0; i < prod_len; ++i) {
		pthread_create(&prod_arr[i], &attr, prod_func, NULL);
	}


	for(size_t i = 0; i < prod_len; ++i) {
		pthread_join(prod_arr[i], NULL);
	}

	pthread_mutex_destroy(&m);
	pthread_attr_destroy(&attr);

	exit(EXIT_SUCCESS);
}
