#include "header.h"
#include "list_tinfo.h"

void print_fd(tinfo_t* topic) {
	if(!topic) {
		return;
	}

	printf("topic->fdarr.sz = %zu\n", topic->fdarr.sz);
	for(size_t i = 0; i < topic->fdarr.sz; ++i) {
		printf("%d is descriptor in topic\n", topic->fdarr.fdarr[i].fd);
	}

	return;
}



int main(void) {
	tinfo_t topic;
	init_tinfo(&topic, "newtopic!");
	tlist_t *root = create_node(&topic, NULL, NULL);

	for(size_t i = 0; i < 20; ++i) {
		push_backf(&topic.fdarr, i);
	}

	print_fd(&topic);

	destroy_tinfo(&topic);
	free_list(&root);
	exit(EXIT_SUCCESS);
}

