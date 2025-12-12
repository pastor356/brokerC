#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <string.h>
#include <stddef.h>
#include <sys/un.h>
#include <signal.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <pthread.h>
#include <poll.h>
#include <errno.h>
#include <stdint.h>

#include "fdarr.h"


#ifndef _POSIX_C_SOURCE
#define _POSIX_C_SOURCE 200809L
#endif

#define SERVSOCK "./serv.sock"
#define VBUFSIZ 64
#define DELIM "|"

extern volatile sig_atomic_t quitflag;

int set_sigact(int signo, void (*sig_h)(int), sigset_t* set);
void sigint(int signo);


typedef struct topic_info {
	fdarr_t* fdarr;
	char* topic_name;
	pthread_mutex_t m;
	fdarr_t* prod_fdarr;
} tinfo_t;
int init_tinfo(tinfo_t* topic, const char* topicname);
int destroy_tinfo(tinfo_t* topic);
int set_topicname_tinfo(tinfo_t* topic, const char* topicname);



typedef struct msg {
	uint32_t hsize;
	uint32_t bsize;
	char* header;
	char* body;
	uint8_t flags;
} msg_t;
int init_msg(msg_t* msg, int del);
int serialize(msg_t* msg, char* serbuf);
int deserialize(char* serbuf, msg_t* msg);
