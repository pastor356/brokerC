#include "header.h"
#include "msg.h"
#include "list_tinfo.h"
#include "client_info.h"
#include "fdarr.h"


int main(int argc, char** argv) {
	if(argc < 4) {
		printf("usage: client <client.sock> <topic_name> <role>\n"
				"where\n\t(char*) client.sock -- path to client's socket,"
				"\t(char*) topic_name is name of the topic you want to subscribe to"
				"\t(int) role is role of client. 1 for PROD and 0 for CONS\n");

		exit(EXIT_FAILURE);
	}
	
	int  role = strtol(argv[3], NULL, 10);
	struct sockaddr_un sun;
	ssize_t slen, sersize;
	int fd;
	cinfo_t* client = NULL;
	char introduce_buf[VBUFSIZ];
	msg_t msg;

	if(init_msg(&msg, 0) < 0) {
		printf("%s:%s:: init_msg() failed\n" __FILE__, __func__);
		exit(EXIT_FAILURE);
	}

	msg.header = argv[2];
	msg.hsize = strlen(argv[2]);


	if((fd = init_client(argv[1], SERVSOCK, &sun, &slen)) < 0) {
		printf("%s:%s:: init_client() failed\n" __FILE__, __func__);
		exit(EXIT_FAILURE);
	}

	client = create_cinfo();
	if(init_cinfo(client, argv[2], role) < 0) {
		printf("%s:%s:: init_cinfo() failed\n" __FILE__, __func__);
		exit(EXIT_FAILURE);
	}

	sersize = serialize_cinfo(client, introduce_buf);

	if(connect(fd, &sun, slen) < 0) {
		perror("connect() failed");
		exit(EXIT_FAILURE);
	}

	if(send(fd, introduce_buf, sersize, 0) < 0) {
		perror("send() failed\n");
	}

	char buf[VBUFSIZ];
	int buflen = 0;
	char serbuf[VBUFSIZ];
	
	while(quitflag != 1) {

		if(role == PROD) {
			
			if((buflen = get_msg(buf, VBUFSIZ)) < 0) {
				printf("%s:%s::get_msg() failed\n", __FILE__, __func__);
			}

			msg.body = buf;
			msg.bsize = buflen;

			if(serialize(&msg, serbuf) < 0) {
				printf("%s:%s::serialize() failed\n", __FILE__, __func__);
			}

			if((nbytessnd = send(fd, serbuf, VBUFSIZ)) < 0) {
				perror("send() failed");
			}

		} else if(role == CONS) {



		}
