#pragma once
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "header.h"

#define DELIM_CINFO "/"

// roles
#define CONS 0
#define PROD 1

typedef struct client_info {
	int role;
	char* topic_name;
} cinfo_t;

cinfo_t* create_cinfo(void);
int init_cinfo(cinfo_t* client, char* topic_name, int role);

int serialize_cinfo(cinfo_t* src, size_t srcsize, char* dst);
int deserialize_cinfo(cinfo_t* dst, char* src);

int destroy_cinfo(cinfo_t* client);
