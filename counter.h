/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#ifndef PI_SEARCH_COUNTER_H_INCLUDED
#define PI_SEARCH_COUNTER_H_INCLUDED

#include "defines.h"
#include <pthread.h>
#include <stdint.h>

typedef struct shared_counter_t {
	pthread_mutex_t mux;
	uint64_t count;
}* shared_counter_p;

extern void shared_counter_init(shared_counter_p, uint64_t count);
extern uint64_t shared_counter_get(shared_counter_p, int incr);

#endif /* PI_SEARCH_COUNTER_H_INCLUDED */
