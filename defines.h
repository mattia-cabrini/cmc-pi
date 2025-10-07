/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#ifndef PI_SEARCH_DEFINES_H_INCLUDED
#define PI_SEARCH_DEFINES_H_INCLUDED

#define _POSIX_C_SOURCE 200112L

#include <stdio.h>
#include <stdlib.h>

/* Warning: block size can be changes but be aware that the output file names
 * and sizes will change accordingly
 */
#define BLOCK_SIZE (65536)

/* Can be changed arbitrarily  */
/* #define MAX_THREADS 64      */

#define assert(cond, code, err_str) {                                          \
	if(!(cond)) {                                                              \
		fprintf(stderr, "%s\n", err_str);                                      \
		exit(code);                                                            \
	}                                                                          \
}

#endif /* PI_SEARCH_DEFINES_H_INCLUDED */
