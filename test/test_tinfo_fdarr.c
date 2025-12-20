#include "test_h/test.h"


int print_fd(tinfo_t* topic) {
	if(!topic) {
		return(-1);
	}
	static int test_number = 0;

	for(size_t i = 0; i < topic->fdarr->sz; ++i) {
		printf("%d is descriptor in test no. %d\n", topic->fdarr->fdarr[i].fd, 
				test_number);
	}

	++test_number;
	printf("\n");
	return(0);
}


void test_tinfo_fdarr(void) {
	printf("\n");
	tinfo_t *tinfo = create_tinfo();


	init_tinfo(tinfo, "new_topic_lalal");
	push_backf(tinfo->fdarr, 3);
	print_fd(tinfo);

	size_t size = 5;
	struct pollfd newfd[size];
	for(size_t i = 0; i < size; ++i) {
		newfd[i] = (struct pollfd) {.fd = 2*i, .events = POLLIN};
		push_backp(tinfo->fdarr, &newfd[i]);

	}

	print_fd(tinfo);
	swap_back(tinfo->fdarr, 3);
	print_fd(tinfo);
	pop_backp(tinfo->fdarr, NULL);
	print_fd(tinfo);

	struct pollfd tmp; 
	pop_backp(tinfo->fdarr, &tmp);
	printf("poped obj: %d and %d\n", tmp.fd, tmp.events);
	
	destroy_tinfo(tinfo);
	exit(EXIT_SUCCESS);
}
