/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#ifndef PI_SEARCH_PI_H_INCLUDED
#define PI_SEARCH_PI_H_INCLUDED

#include <stdint.h>

#ifdef DEBUG
extern void pi_test_math(const char* what, char **args);
#endif

extern uint8_t pi_byte_at(unsigned int);

/* The buffer must have at least size 2 */
extern uint64_t pi_8bytes_at(unsigned int);

#endif /* PI_SEARCH_PI_H_INCLUDED */
