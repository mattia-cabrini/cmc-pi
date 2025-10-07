/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#ifndef PI_SEARCH_TREE_H_INCLUDED
#define PI_SEARCH_TREE_H_INCLUDED

#include "defines.h"
#include <pthread.h>
#include <stdint.h>

typedef struct node_t {
	uint64_t index;
	unsigned char x;

	struct node_t* left;
	struct node_t* right;
}* node_p;

typedef struct shared_tree_t {
	pthread_mutex_t mux;	
	pthread_cond_t waiter;	

	node_p root;
}* shared_tree_p;

extern void shared_tree_init(shared_tree_p T);

/* Thread safe */
extern void shared_tree_add(shared_tree_p T, uint64_t index, unsigned char x);

/* Retrieve the minimum stored index
 * Thread Safe
 */
extern uint64_t shared_tree_probe(shared_tree_p T);

/* Retieve n values for the n smallest indexes
 * - Thread safe in the sense that it only reads actual data;
 * - NOT thread safe in the sense that only one thread should call 
 *   shared_tree_get_unset.
 */
extern int shared_tree_get_unset(shared_tree_p T, unsigned char* B, int n);

#ifdef DEBUG
extern void shared_tree_test(void);
#endif

#endif /* PI_SEARCH_TREE_H_INCLUDED */
