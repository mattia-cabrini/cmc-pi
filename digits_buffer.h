/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#ifndef PI_SEARCH_DIGITS_BUFFER_H_INCLUDED
#define PI_SEARCH_DIGITS_BUFFER_H_INCLUDED

#include "defines.h"
#include <pthread.h>
#include <stdint.h>

#define SHARED_DIGITS_BUF_SIZE 8192

typedef struct shared_digits_buf_t {
	pthread_mutex_t mux;	
	pthread_cond_t waiter_get;	
	pthread_cond_t waiter_set;	

	unsigned char X[SHARED_DIGITS_BUF_SIZE];
	int SET[SHARED_DIGITS_BUF_SIZE];

	int cur;
	int start;
	int count; /* Count set */
}* shared_digits_buf_p;

extern void shared_digits_buf_init(shared_digits_buf_p B, uint64_t start);

/* Thread safe */
extern void shared_digits_buf_put(
	shared_digits_buf_p B, uint64_t index, unsigned char x
);

/* Thread safe */
extern int shared_digits_buf_pop(
	shared_digits_buf_p T, unsigned char* X, int n
);

#endif /* PI_SEARCH_DIGITS_BUFFER_H_INCLUDED */
