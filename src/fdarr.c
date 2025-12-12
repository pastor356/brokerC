#include "fdarr.h"


int reserve(fdarr_t* arr, size_t cap) {
	if(!arr) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	struct pollfd* newarr = (struct pollfd*) malloc(cap * sizeof(struct pollfd));
	if(!newarr) {
		perror("init_fdarr(): malloc() failed\n");
	}

	if(arr->fdarr != NULL) {
		for(size_t i = 0; i < arr->sz; ++i) {
			newarr[i] = arr->fdarr[i];
		}
	
		free(arr->fdarr);
	}

	arr->fdarr = newarr;
	arr->cap = cap;

	return(0);
}





int init_fdarr(fdarr_t** arr, size_t c) {
	if(!arr) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	*arr = (fdarr_t*) malloc(sizeof(fdarr_t));
	
	if(*arr == NULL) {
		printf("%s: malloc() failed\n", __func__);
		return(-1);
	}

	(*arr)->fdarr = NULL;
	if(reserve(*arr, c) < 0) return(-1);
	(*arr)->sz = 0;

	return(0);
}


int destroy_fdarr(fdarr_t* arr) {
	if(!arr && !arr->fdarr) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(arr->fdarr) free(arr->fdarr);
	arr->fdarr = NULL;
	arr->sz = arr->cap = 0;

	free(arr);
	
	return(0);
}


int push_backp(fdarr_t* arr, struct pollfd* fd) {
	if(!arr && !arr->fdarr && !fd) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(arr->sz == arr->cap) {
		if(reserve(arr, arr->cap * 2) < 0) return(-1);
	}

	arr->fdarr[arr->sz++] = *fd;

	return(0);
}

int push_backf(fdarr_t* arr, int fd) {
	if(!arr && !arr->fdarr) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(arr->sz == arr->cap) {
		if(reserve(arr, arr->cap * 2) < 0) return(-1);
	}
	
	arr->fdarr[arr->sz].fd = fd;
	arr->fdarr[arr->sz++].events = POLLIN;

	return(0);
}



		


