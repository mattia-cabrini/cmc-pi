/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include "pi.h"
#include "math.h"
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <limits.h>

#ifdef DEBUG
#include <stdlib.h>
#include <string.h>
#endif

typedef long double fx_t;

#if !defined(__STDC_VERSION__) && __STDC_VERSION__ < 199901L
long double fmodl(long double, long double);
long double powl(long double x, long double y);
long double fabsl(long double x);
#endif

#define FX_T_FMT "%Lg"

#define std_fmod_x fmodl
#define std_fabs_x fabsl
#define std_pow_x powl

fx_t fmod_x(fx_t, fx_t);
fx_t pi_bbp_sum_x(uint64_t p);
fx_t pi_bbp_sum_arg_x(fx_t k, uint64_t p);
fx_t pi_bbp_sum_arg_part_mod_x(fx_t k, fx_t n, fx_t d, uint64_t p);

fx_t exp_mod(uint64_t b, uint64_t e, uint64_t m);

#ifdef DEBUG
/* start: # hex digit */
void prec_x(int start, int step);
#endif

uint8_t pi_byte_at(unsigned int n) {
    return (uint64_t)(pi_bbp_sum_x(2u * n + 1u)) >> 48;
}

uint64_t pi_8bytes_at(unsigned int n) {
    fx_t d = std_pow_x(16, 15) * pi_bbp_sum_x(2u * n + 1u);
	return (uint64_t)d;
}

#define pi_bbp_sum_arg_part(k, n, d) ( n/(8.0*k+d) )

fx_t fmod_x(fx_t a, fx_t m) {
	fx_t res;

	res = std_fmod_x(a, m);
	return res > 0 ? res : res + m;
}


fx_t pi_bbp_sum_arg_part_mod_x(fx_t k, fx_t n, fx_t d, uint64_t p) {
	fx_t k8 = 8.0*k;
	fx_t k8_d = k8 + d;
	
	fx_t num = 16 * fmod_x(fmod_x(n, k8_d) * exp_mod(16, p - k - 1, k8_d), k8_d);

	return num / k8_d;
}

fx_t exp_mod(uint64_t b, uint64_t e, uint64_t m) {
	uint64_t res = 1;

	for (b %= m; e > 0; ) {
		if (e & 1) {
			res *= b;
			res %= m;
			--e;
		}
		if (e > 0) {
			b = (b * b) % m;
			e >>= 1;
		}
	}

	return res % m;
}

fx_t pi_bbp_sum_arg_x(fx_t k, uint64_t p) {
	if (k >= p)
    	return pow(16.0, p-k)*( pi_bbp_sum_arg_part(k, 4.0L, 1.0L)
				- pi_bbp_sum_arg_part(k, 2.0L, 4.0L)
				- pi_bbp_sum_arg_part(k, 1.0L, 5.0L)
				- pi_bbp_sum_arg_part(k, 1.0L, 6.0L) );

  return pi_bbp_sum_arg_part_mod_x(k, 4, 1, p) 
	  - pi_bbp_sum_arg_part_mod_x(k, 2, 4, p) 
	  - pi_bbp_sum_arg_part_mod_x(k, 1, 5, p) 
	  - pi_bbp_sum_arg_part_mod_x(k, 1, 6, p);
}

fx_t pi_bbp_sum_x(uint64_t p) {
	fx_t sum = 0.0;
	fx_t sum_next = 0.0;
	fx_t sum_part = 0.0;
	fx_t k = 0.0;

	for (k = 0.0; k <= UINT64_MAX / 8 - 1; k += 1) {
    	sum_part = fmod_x(pi_bbp_sum_arg_x(k, p), 16.0);
		sum_next = sum + sum_part;

    	if (std_fabs_x(sum_next - sum ) < 1e-17)
      		break;

    	sum = sum + sum_part;
	}

  	sum = fmod_x(sum, 16);

	return sum;
}

#ifdef DEBUG
void pi_test_math(const char* what, char **args) {
	fx_t x80;

	if (!strcmp(what, "exp_mod")) {
		printf("exp_mod(b = %s, e = %s, m = %s) = "
			FX_T_FMT	
			"\n",
			args[0], args[1], args[2],
			exp_mod(atoi(args[0]), atoi(args[1]), atoi(args[2]))
		);
		return;
	}
	if (!strcmp(what, "sum_arg_part")) {
		printf("sum_arg_part(k = %s, n = %s, d = %s) = "
			FX_T_FMT	
			"\n",
			args[0], args[1], args[2],
			pi_bbp_sum_arg_part(
				(fx_t) atoi(args[0]),
				(fx_t) atoi(args[1]),
				(fx_t) atoi(args[2])
			)
		);
		return;
	}
	if (!strcmp(what, "sum_arg_part_mod_x")) {
		printf("sum_arg_part_mod_x(k = %s, n = %s, d = %s, p = %s) = "
			FX_T_FMT	
			"\n",
			args[0], args[1], args[2], args[3],
			pi_bbp_sum_arg_part_mod_x(
				atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3])
			)
		);
		return;
	}
	if (!strcmp(what, "sum_x")) {
		x80 = pi_bbp_sum_x(atoi(args[0]));
		printf("sum(p = %s) = %LA\n", args[0], x80);
		printf("sum(p = %s) = %Lg\n", args[0], x80);
		printf("sum(p = %s) * 65536 = %X\n", args[0], (int)(x80 * 65536));
		return;
	}
	if (!strcmp(what, "byte_at")) {
		printf("byte_at(p = %s) = %-2X\n",
			args[0], pi_byte_at(atoi(args[0]))
		);
		return;
	}
	if (!strcmp(what, "8bytes_at")) {	
#ifdef __clang__
		printf("8bytes_at(p = %s) = %-16llX\n",
#else
		printf("8bytes_at(p = %s) = %-16lX\n",
#endif
			args[0], pi_8bytes_at(atoi(args[0]))
		);
		return;
	}
	if (!strcmp(what, "prec_x")) {	
		prec_x(atoi(args[0]), atoi(args[1]));
		return;
	}

	printf("???\n");
}

void prec_x(int start, int step) {
	fx_t sum_count;
	fx_t sum_start;
	fx_t sum_start_it;
	int digit;
	int count;

	printf("#;Count OK;SUM<80>*2^32\n");

	for (; start != INT_MAX; start += step) {
		sum_start = sum_start_it = pi_bbp_sum_x(start);
		
		/* Skip trivial digit */
		digit = (int)fmod_x(sum_start_it, 16);
		sum_start_it -= digit;
		sum_start_it *= 16;

		for (count = 1; count < 16; ++count) {
			digit = (int)fmod_x(sum_start_it, 16);
			sum_start_it -= digit;
			sum_start_it *= 16;
			
			sum_count = pi_bbp_sum_x(start + count);
			if (digit != (int)fmod_x(sum_count, 16))
				break;
		}

#ifdef __clang__
		printf("%d;%d;%llX\n",
#else
		printf("%d;%d;%lX\n",
#endif
			start, count, (uint64_t)(sum_start * std_pow_x(16, 8))
		);

		if (step > 100)
			fflush(stdout);
	}
}
#endif
