/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include "defines.h"
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <stdint.h>

#include "pi.h"
#include "counter.h"
#include "digits_buffer.h"

typedef struct calc_args_t {
	shared_counter_p C;
	shared_digits_buf_p T;
}* calc_args_p;

typedef struct printer_args_t {
	shared_digits_buf_p T;
	int start;
}* printer_args_p;

void* printer_worker(void* Ap);
void* calc_worker(void* Ap);

/*
 * argv
 * [0]: ...
 * [1]: start (block size 65536)
 * [2]: calc threads
 * 
 * or... ifdef DEBUG
 * [0]: ...
 * [1]: test-math
 * [2]: func
 * [n]: ...
 */
int main(int argc, char **argv)
{
	int start;
	int thread_n;
	int i;
	/* pthread_t threads[MAX_THREADS]; */
	struct shared_digits_buf_t T;
	struct shared_counter_t C;
	struct printer_args_t print_A;
	struct calc_args_t calc_A;
	void *dummy_ret;

#ifdef DEBUG
	if(argc > 1 && !strcmp(argv[1], "test-math")) {
		pi_test_math(argv[2], argv + 3);
		exit(0);
	}
#endif

    if (argc != 3)
    {
        fprintf(stderr, "Usage: %s count threads\n", argv[0]);
        return 1;
    }

	start = atoi(argv[1]);
	thread_n = atoi(argv[2]);

	/*
	if (thread_n > MAX_THREADS) {
		fprintf(stderr, "Too many threads. MAX_THREADS is %d\n", MAX_THREADS);
		exit(1);
	}
	*/

	printf("%-11s %d;\n", "Block Size:", BLOCK_SIZE);
	printf("%-11s %d;\n", "Start:", start * BLOCK_SIZE);
	printf("%-11s %d + 1;\n", "Threads:", thread_n);
	printf("In progress...\n");
	
	shared_digits_buf_init(&T, start * BLOCK_SIZE);
	shared_counter_init(&C, start * BLOCK_SIZE);
	
	print_A.T = &T;
	print_A.start = start;

	calc_A.C = &C;
	calc_A.T = &T;

	for(i = 0; i < thread_n; ++i) {
		pthread_t th;
		pthread_create(&th, NULL, calc_worker, &calc_A);
	}

	/*
	pthread_create(&threads[0], NULL, printer_worker, &print_A);

	for(i = 0; i < thread_n; ++i)
		pthread_join(threads[i], &dummy_ret);
	*/
	
	printer_worker(&print_A);	

    return 0;
}

void* printer_worker(void* Ap) {
	printer_args_p A = Ap;
	int current_block = A->start; /* Status and file name */

	unsigned char X[BLOCK_SIZE]; /* Digits read when calling pop */
	int xn = BLOCK_SIZE;         /* X length */
	int xcur = 0;                /* Next buffer (X) position to write into */

	char path[64]; /* File name */
	FILE* fp;      /* File pointer */
	int i;         /* Any use as iterator */

	for(;;) {	
		xcur = xcur + shared_digits_buf_pop(A->T, X + xcur, xn - xcur);

		/* If buffer is full, dump into a new file */
		if (xcur >= BLOCK_SIZE) {
			sprintf(path, "pi-search-%010d", current_block);
		
			printf("Block %d ok: writing on %s\n", current_block, path);

			fp = fopen(path, "w+");
			assert(fp != NULL, 1, "--fopen; Could not print block");
		
			if(fwrite(X, sizeof(char), xn, fp) != xn)
				assert(fp != NULL, 1, "--fwrite; Could not print block");

			fclose(fp);

			++current_block;
			xcur = 0;
		}
	}
}

void* calc_worker(void* Ap) {
	calc_args_p A = Ap;
	uint64_t next;
	unsigned char x;

	for(;;) {
		next = shared_counter_get(A->C);
		x = pi_byte_at(next);

		if ((next & 0x7FF) == 0) {
			printf("--> %ld\r", next);
			fflush(stdout);
		}

		shared_digits_buf_put(A->T, next, x);
	}
}
