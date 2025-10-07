/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include <stdlib.h>

#ifdef DEBUG
#include <stdio.h>
#endif

#include "tree.h"

#ifdef DEBUG
static int node_check(node_p N);
static int node_check_ok_left(node_p N, uint64_t index);
static int node_check_ok_right(node_p N, uint64_t index);
static int node_search(node_p N, uint64_t index);
static void node_print(node_p N);
static int node_count(node_p N);
#endif

static node_p node_new(uint64_t index, unsigned char x, node_p left, node_p right) {
	node_p N;

	N = malloc(sizeof(struct node_t));
	assert(N != NULL, 1, "Out of memory");

	N->index = index;
	N->x = x;
	N->left = left;
	N->right = right;

	return N;
}

static node_p node_free(node_p N, node_p ret) {
	free(N);
	return ret;
}

void shared_tree_init(shared_tree_p T) {
	pthread_mutex_init(&T->mux, NULL);
	pthread_cond_init(&T->waiter, NULL);
	T->root = NULL;
}

void shared_tree_add(shared_tree_p T, uint64_t index, unsigned char x) {
	node_p N;
	node_p Nprev;

	pthread_mutex_lock(&T->mux);
	if (T->root == NULL) {
		T->root = node_new(index, x, NULL, NULL);
	} else {
		Nprev = NULL;
		N = T->root;
		
		for(;;) {
			if (index < N->index) {
				Nprev= N;
				N = N->left;

				if (N == NULL) {
					Nprev->left = node_new(index, x, NULL, NULL);
					break;

				} else if (Nprev->left->index < index) {
					Nprev->left = node_new(index, x, N, NULL);
					
					if (N->right != NULL && N->right->index > index) {
						Nprev->left->right = N->right;
						N->right = NULL;
					}

					break;
				}
			} else {
				Nprev= N;
				N = N->right;

				if (N == NULL) {
					Nprev->right = node_new(index, x, NULL, NULL);
					break;

				} else if (Nprev->right->index > index) {
					Nprev->right = node_new(index, x, NULL, N);
					
					if (N->left != NULL && N->left->index < index) {
						Nprev->right->left = N->left;
						N->left = NULL;
					}

					break;
				}
			}
		}

#ifdef DEBUG
		assert(node_check(T->root), 2, "INVALID TREE");
#endif
	}
	pthread_cond_signal(&T->waiter);
	pthread_mutex_unlock(&T->mux);
}

/* Retrieve the minimum stored index */
uint64_t shared_tree_probe(shared_tree_p T) {
	node_p N;
	uint64_t index;

	pthread_mutex_lock(&T->mux);
	while (T->root == NULL) {
		pthread_cond_wait(&T->waiter, &T->mux);
	}

	N = T->root;
	while(N != NULL && N->left != NULL)
		N = N->left;

	index = N->index;
	pthread_mutex_unlock(&T->mux);
	return index;
}

/* Retieve n values for the n smallest indexes */
int shared_tree_get_unset(shared_tree_p T, unsigned char* B, int n) {
	node_p N;
	node_p Nprev;
	unsigned char x;
	int cur;
	
	pthread_mutex_lock(&T->mux);

	for(cur = 0; cur < n; ++cur) {
		if (T->root == NULL) {
			pthread_mutex_unlock(&T->mux);
			return cur;
		}

		if(T->root->left == NULL) {
			B[cur] = T->root->x;
			T->root = node_free(T->root, T->root->right);
			continue;
		}

		Nprev = NULL;
		N = T->root;
		while(N != NULL && N->left != NULL) {
			Nprev= N;
			N = N->left;
		}

		B[cur] = N->x;
		Nprev->left = node_free(N, N->right);	
	}

	pthread_mutex_unlock(&T->mux);
	return n;
}

#ifdef DEBUG
void shared_tree_test(void) {
	int i;
	const int max = 10;
	struct shared_tree_t T;
	char X[1];
	int getr;

	shared_tree_init(&T);
	
	for(i = max; i >= 0; --i)
		shared_tree_add(&T, i, i + 1);
	
	for(i = 0; i <= max; ++i) {
		if (shared_tree_probe(&T) != i) {
			fprintf(stderr, "probe failed at %d\n", i);
			exit(1);
		}

		getr = shared_tree_get_unset(&T, X, sizeof(X) / sizeof(char));
		if (getr != 1) {
			fprintf(stderr, "get/unset failed at %d\n", i);
			exit(1);
		}
	}

	getr = shared_tree_get_unset(&T, X, sizeof(X) / sizeof(char));
	if (getr != 0) {
		fprintf(stderr, "get/unset failed beyond max\n");
		exit(1);
	}

	fprintf(stderr, "OK\n");
	exit(0);
}

static int node_check_ok_left(node_p N, uint64_t index) {
	if (N == NULL)
		return 1;
	
	if (N->index > index)
		return 0;

	return node_check_ok_left(N->left, index) && node_check_ok_left(N->right, index);
}

static int node_check_ok_right(node_p N, uint64_t index) {
	if (N == NULL)
		return 1;
	
	if (N->index < index)
		return 0;

	return node_check_ok_right(N->left, index) && node_check_ok_right(N->right, index);
}


static int node_check(node_p N) {
	if (N == NULL)
		return 1;

	if (!node_check_ok_left(N->left, N->index))
		return 0;

	if (!node_check_ok_right(N->right, N->index))
		return 0;

	return node_check(N->left) && node_check(N->right);
}

static int node_search(node_p N, uint64_t index) {
	if (N == NULL)
		return 0;
	
	if (N->index == index)
		return 1;

	return node_search(N->left, index) && node_search(N->right, index);
}

static void node_print(node_p N) {
	if (N == NULL)
		return;

	node_print(N->left);

	printf("%lu;\n", N->index);

	node_print(N->right);
}

static int node_count(node_p N) {
	if (N == NULL)
		return 0;

	return node_count(N->left) + 1 + node_count(N->right);
}
#endif
