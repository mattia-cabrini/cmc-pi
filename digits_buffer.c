/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include "defines.h"
#include <pthread.h>
#include <stdint.h>
#include <string.h>

#include "digits_buffer.h"

void shared_digits_buf_init(shared_digits_buf_p B, uint64_t start) {
	pthread_mutex_init(&B->mux, NULL);
	pthread_cond_init(&B->waiter_get, NULL);
	pthread_cond_init(&B->waiter_set, NULL);

	B->start = start;
	B->cur = 0;
	B->count = 0;
	memset(B->SET, 0, sizeof(B->SET));
}

/* Thread safe */
void shared_digits_buf_put(
	shared_digits_buf_p B, uint64_t index, unsigned char x
) {
	int delta = 0;
	int pos = 0;

	pthread_mutex_lock(&B->mux);	
	
	delta = index - B->start;
	while(delta > SHARED_DIGITS_BUF_SIZE) {
		pthread_cond_wait(&B->waiter_set, &B->mux);	
		delta = index - B->start;
	}

	pos = B->cur + delta;
	if(pos >= SHARED_DIGITS_BUF_SIZE) pos -= SHARED_DIGITS_BUF_SIZE;

	assert(B->SET[pos] == 0, 1, "shared_digits_buf_put: SET is 1");

	B->X[pos] = x;
	B->SET[pos] = 1;
	++B->count;

	if (B->count > .8*SHARED_DIGITS_BUF_SIZE) 
		pthread_cond_signal(&B->waiter_get);

	pthread_mutex_unlock(&B->mux);	
}

/* Thread safe */
int shared_digits_buf_pop(shared_digits_buf_p B, unsigned char* X, int n) {
	int npart = 0;

	pthread_mutex_lock(&B->mux);

	while(B->SET[B->cur] == 0)
		pthread_cond_wait(&B->waiter_get, &B->mux);
	
	for(npart = 0; B->SET[B->cur] && npart < n; ++npart) {
		X[npart] = B->X[B->cur];
		B->SET[B->cur] = 0;

		++B->cur;
		if(B->cur >= SHARED_DIGITS_BUF_SIZE) B->cur -= SHARED_DIGITS_BUF_SIZE;

		++B->start;
		--B->count;
	}

	pthread_cond_broadcast(&B->waiter_set);
	pthread_mutex_unlock(&B->mux);

	return npart;
}

