/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include "counter.h"

void shared_counter_init(shared_counter_p C, uint64_t count) {
	pthread_mutex_init(&C->mux, NULL);
	C->count = count;
}

uint64_t shared_counter_get(shared_counter_p C, int incr) {
	uint64_t cc;

	pthread_mutex_lock(&C->mux);
	cc = C->count;
	C->count += incr;
	pthread_mutex_unlock(&C->mux);

	return cc;
}

