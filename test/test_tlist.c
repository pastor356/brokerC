#include "header.h"
#include "list_tinfo.h"


int main(void) {
	tinfo_t topic;

	init_tinfo(&topic, "newtopic!");
	push_backf(&topic.fdarr, 4);

	tlist_t *root = create_node(&topic, NULL, NULL);

	free_list(&root);
	exit(EXIT_SUCCESS);
}

