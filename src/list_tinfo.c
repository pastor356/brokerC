#include "header.h"
#include "fdarr.h"
#include "list_tinfo.h"


tlist_t* create_node(tinfo_t* t, tlist_t* p, tlist_t* n) {
	tlist_t* newnode = (tlist_t*) malloc(sizeof(tlist_t));
	if(!newnode) {
		printf("%s: malloc() failed\n", __func__);
		return(NULL);
	}

	//newnode->topic = (tinfo_t*) malloc(sizeof(tinfo_t));
	if(init_tinfo(newnode->topic, t->topic_name) < 0) {
		printf("%s: init_tinfo() failed\n", __func__);
	}

	if(!newnode->topic) {
		printf("%s: malloc() failed\n", __func__);
		return(NULL);
	}

	if(!p) newnode->prev = p;
	if(!n) newnode->next = n;
	
	return(newnode);
}


int push_back(tlist_t** root, tinfo_t* topic) {
	if(!topic) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(*root != NULL) {
		tlist_t* curr = *root;
		while(curr->next != NULL) {
			curr = curr->next;
		}

		curr->next = create_node(topic, curr, NULL);
		if(!curr->next) {
			printf("%s: malloc() failed\n", __func__);
			return(-1);
		}
	} else {
		*root = create_node(topic, NULL, NULL);
	}

	return(0);
}


int pop_back(tlist_t** root, tinfo_t* poped_topic) {
	if(!root) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	tlist_t* node_to_pop = NULL;

	if(!(*root)->next) {
		node_to_pop = *root;

	} else {
		tlist_t* curr = *root;
		while(curr->next != NULL) {
			curr = curr->next;
		}

		node_to_pop = curr;
	}

	if(!poped_topic) *poped_topic = *node_to_pop->topic;

	if(release_node(node_to_pop) < 0) {
		printf("%s: release_node() failed\n", __func__);
		return(-1);
	}

	return(0);
}












int release_node(tlist_t* node) {
	if(!node) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if(destroy_tinfo(node->topic) < 0) {
		printf("%s: destroy_tinfo failed\n", __func__);
		return(-1);
	}

	node->prev = NULL;
	node->next = NULL;
	free(node);

	return(0);
}


int free_list(tlist_t** root) {
	if(!root) {
		printf("%s: bad params\n", __func__);
		return(-1);
	}

	if((*root)->next != NULL) {
		tlist_t* curr = *root;
		tlist_t* next = NULL;
		while(curr->next != NULL) {
			next = curr->next;
			release_node(curr);
			curr = next->next;
		}

	} else {
		release_node(*root);
	}

	return(0);
}
