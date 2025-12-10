#include "header.h"
#include "list_tinfo.h"

void print_fd(tinfo_t* topic) {
	if(!topic) {
		return;
	}

	static int test_no = 0;

	printf("\n\ntest number: %d\ntopic: %s\n", test_no, topic->topic_name);

	printf("topic->fdarr.sz = %zu\n", topic->fdarr.sz);
	for(size_t i = 0; i < topic->fdarr.sz; ++i) {
		printf(" %d |", topic->fdarr.fdarr[i].fd);
	}

	printf("\n");

	++test_no;

	return;
}

void print_list(tlist_t* root) {
	if(root == NULL) {
		return;
	}

	tlist_t* tmp = root;
	print_fd(&(tmp->topic));

	while(tmp->next != NULL) {
		print_fd(tmp->topic);
		tmp = tmp->next;
	}

	return;
}



int main(void) {
	tinfo_t topic;
	init_tinfo(&topic, "newtopic!");

	tinfo_t topic2;
	init_tinfo(&topic2, "topic2");

	tinfo_t topic3;
	init_tinfo(&topic3, "topic3");


	tlist_t *root = create_node(&topic, NULL, NULL);

	for(size_t i = 0; i < 20; ++i) {
		push_backf(&topic.fdarr, i);
	}


	for(size_t i = 0; i < 10; ++i) {
		push_backf(&topic2.fdarr, i);
	}

	push_back(&root, &topic2);
	print_list(root);
	remove_at(&root, 0);


	tlist_t* tmp = root;
	while(tmp->next != NULL) {
		print_fd(&tmp->topic);
		tmp = tmp->next;
	}

	print_fd(&topic);
	print_fd(&topic2);
	print_fd(&topic3);



	destroy_tinfo(&topic);
	destroy_tinfo(&topic2);
	destroy_tinfo(&topic3);

	free_list(&root);
	exit(EXIT_SUCCESS);
}

