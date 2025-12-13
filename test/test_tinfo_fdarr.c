#include "test_h/test.h"

int print_fd(tinfo_t* topic) {
	if(!topic) {
		return(-1);
	}
	static int test_number = 0;



	for(size_t i = 0; i < topic->fdarr.sz; ++i) {
		printf("%d is descriptor in test no. %d\n", topic->fdarr.fdarr[i].fd, 
				test_number);
	}

	++test_number;
	printf("\n");
	return(0);
}



void test_tinfo_fdarr(void) {
	printf("\n");
	tinfo_t tinfo;

	init_tinfo(&tinfo, "new_topic_lalal");
	push_backf(&tinfo.fdarr, 3);
	print_fd(&tinfo);

	struct pollfd newfd = {.fd = 4, .events = POLLIN};
	push_backp(&tinfo.fdarr, &newfd);
	print_fd(&tinfo);

	destroy_tinfo(&tinfo);
	exit(EXIT_SUCCESS);
}

