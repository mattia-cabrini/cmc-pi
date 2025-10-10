/* Copyright (c) 2025 Mattia Cabrini */
/* SPDX-License-Identifier: MIT      */

#include "pi.h"
#include "math.h"
#include <stdio.h>
#include <math.h>
#include <stdint.h>
#include <limits.h>

typedef double f64_t;
typedef long double f80_t;

#ifdef DEBUG
#include <stdlib.h>
#include <string.h>
#endif

#if !defined(__STDC_VERSION__) && __STDC_VERSION__ < 199901L
long double fmodl(long double, long double);
long double powl(long double x, long double y);
long double fabsl(long double x);
#endif

f64_t exp_mod(uint64_t b, uint64_t e, uint64_t m);

f64_t fmod64(f64_t, f64_t);
f64_t pi_bbp_sumd(uint64_t p);
f64_t pi_bbp_sum_argd(f64_t k, uint64_t p);
f64_t pi_bbp_sum_arg_part_modd(f64_t k, f64_t n, f64_t d, uint64_t p);

f80_t fmod80(f80_t, f80_t);
f80_t pi_bbp_sumld(uint64_t p);
f80_t pi_bbp_sum_argld(f80_t k, uint64_t p);
f80_t pi_bbp_sum_arg_part_modld(f80_t k, f80_t n, f80_t d, uint64_t p);

#ifdef DEBUG
/* start: # hex digit */
void cmp_64_80(int start);
void prec_64(int start, int step);
void prec_80(int start, int step);
#endif

uint8_t pi_byte_at(unsigned int n) {
    f64_t d = pi_bbp_sumd(2u * n + 1u);
    return (uint8_t)(d * 16);
}

uint64_t pi_8bytes_at(unsigned int n) {
    f80_t d = powl(16, 15) * pi_bbp_sumld(2u * n + 1u);
	return (uint64_t)d;
}

#define pi_bbp_sum_arg_part(k, n, d) ( n/(8.0*k+d) )

f64_t fmod64(f64_t a, f64_t m) {
	f64_t res;

	res = fmod(a, m);
	return res > 0 ? res : res + m;
}

f64_t pi_bbp_sum_arg_part_modd(f64_t k, f64_t n, f64_t d, uint64_t p) {
	f64_t k8 = 8.0*k;
	f64_t k8_d = k8 + d;
	
	f64_t num = 16 * fmod64(fmod64(n, k8_d) * exp_mod(16, p - k - 1, k8_d), k8_d);

	return num / k8_d;
}

f80_t fmod80(f80_t a, f80_t m) {
	f80_t res;

	res = fmodl(a, m);
	return res > 0 ? res : res + m;
}


f80_t pi_bbp_sum_arg_part_modld(f80_t k, f80_t n, f80_t d, uint64_t p) {
	f80_t k8 = 8.0*k;
	f80_t k8_d = k8 + d;
	
	f80_t num = 16 * fmod80(fmod80(n, k8_d) * exp_mod(16, p - k - 1, k8_d), k8_d);

	return num / k8_d;
}

f64_t exp_mod(uint64_t b, uint64_t e, uint64_t m) {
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

f64_t pi_bbp_sum_argd(f64_t k, uint64_t p) {
	if (k >= p)
    	return pow(16.0, p-k)*( pi_bbp_sum_arg_part(k, 4.0, 1.0)
				- pi_bbp_sum_arg_part(k, 2.0, 4.0)
				- pi_bbp_sum_arg_part(k, 1.0, 5.0)
				- pi_bbp_sum_arg_part(k, 1.0, 6.0) );

  return pi_bbp_sum_arg_part_modd(k, 4, 1, p) 
	  - pi_bbp_sum_arg_part_modd(k, 2, 4, p) 
	  - pi_bbp_sum_arg_part_modd(k, 1, 5, p) 
	  - pi_bbp_sum_arg_part_modd(k, 1, 6, p);
}

f80_t pi_bbp_sum_argld(f80_t k, uint64_t p) {
	if (k >= p)
    	return pow(16.0, p-k)*( pi_bbp_sum_arg_part(k, 4.0L, 1.0L)
				- pi_bbp_sum_arg_part(k, 2.0L, 4.0L)
				- pi_bbp_sum_arg_part(k, 1.0L, 5.0L)
				- pi_bbp_sum_arg_part(k, 1.0L, 6.0L) );

  return pi_bbp_sum_arg_part_modld(k, 4, 1, p) 
	  - pi_bbp_sum_arg_part_modld(k, 2, 4, p) 
	  - pi_bbp_sum_arg_part_modld(k, 1, 5, p) 
	  - pi_bbp_sum_arg_part_modld(k, 1, 6, p);
}

f64_t pi_bbp_sumd(uint64_t p) {
	f64_t sum = 0.0;
	f64_t sum_next = 0.0;
	f64_t sum_part = 0.0;
	f64_t k = 0.0;

	for (k = 0.0; k <= UINT64_MAX / 8 - 1; k += 1) {
    	sum_part = fmod64(pi_bbp_sum_argd(k, p), 16.0);
		sum_next = sum + sum_part;

    	if (fabs(sum_next - sum ) < 1e-17)
      		break;

    	sum = sum + sum_part;
	}

  	sum = fmod64(sum, 16);

	if (sum < 0) sum += 16;

	return sum;
}

f80_t pi_bbp_sumld(uint64_t p) {
	f80_t sum = 0.0;
	f80_t sum_next = 0.0;
	f80_t sum_part = 0.0;
	f80_t k = 0.0;

	for (k = 0.0; k <= UINT64_MAX / 8 - 1; k += 1) {
    	sum_part = fmod64(pi_bbp_sum_argld(k, p), 16.0);
		sum_next = sum + sum_part;

    	if (fabsl(sum_next - sum ) < 1e-17)
      		break;

    	sum = sum + sum_part;
	}

  	sum = fmod64(sum, 16);

	return sum;
}

#ifdef DEBUG
void pi_test_math(const char* what, char **args) {
	f64_t x64;
	f80_t x80;

	if (!strcmp(what, "exp_mod")) {
		printf("exp_mod(b = %s, e = %s, m = %s) = %g\n",
			args[0], args[1], args[2],
			exp_mod(atoi(args[0]), atoi(args[1]), atoi(args[2]))
		);
		return;
	}
	if (!strcmp(what, "sum_arg_part")) {
		printf("sum_arg_part(k = %s, n = %s, d = %s) = %g\n",
			args[0], args[1], args[2],
			pi_bbp_sum_arg_part(atoi(args[0]), atoi(args[1]), atoi(args[2]))
		);
		return;
	}
	if (!strcmp(what, "sum_arg_part_modd")) {
		printf("sum_arg_part_modd(k = %s, n = %s, d = %s, p = %s) = %g\n",
			args[0], args[1], args[2], args[3],
			pi_bbp_sum_arg_part_modd(
				atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3])
			)
		);
		return;
	}
	if (!strcmp(what, "sum_arg_part_modld")) {
		printf("sum_arg_part_modld(k = %s, n = %s, d = %s, p = %s) = %Lg\n",
			args[0], args[1], args[2], args[3],
			pi_bbp_sum_arg_part_modld(
				atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3])
			)
		);
		return;
	}
	if (!strcmp(what, "sumd")) {
		x64 = pi_bbp_sumd(atoi(args[0]));
		printf("sum(p = %s) = %A\n", args[0], x64);
		printf("sum(p = %s) = %g\n", args[0], x64);
		printf("sum(p = %s) * 65536 = %X\n", args[0], (int)(x64 * 65536));
	}
	if (!strcmp(what, "sumld")) {
		x80 = pi_bbp_sumld(atoi(args[0]));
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
	if (!strcmp(what, "cmp_64_80")) {	
		cmp_64_80(atoi(args[0]));
		return;
	}
	if (!strcmp(what, "prec_64")) {	
		prec_64(atoi(args[0]), atoi(args[1]));
		return;
	}
	if (!strcmp(what, "prec_80")) {	
		prec_80(atoi(args[0]), atoi(args[1]));
		return;
	}

	printf("???\n");
}

void cmp_64_80(int start) {
	f64_t s64;
	f80_t s80;
	f64_t x64;
	f80_t x80;
	int digit64;
	int digit80;
	int count;

	printf("Digit;Count;SUM<64>;SUM<80>;(int)SUM<64>*Count;(int)SUM<80>*Count\n");
	for(; start != INT_MAX; ++start) {
		x64 = s64 = pi_bbp_sumd(start);
		x80 = s80 = pi_bbp_sumld(start);

		for(count = 0; count < 15 ; ++count) {
			digit64 = (int)fmod64(s64, 16.0L);
			digit80 = (int)fmod80(s80, 16.0L);

			if (digit64 != digit80)
				break;
			
			s64 -= digit64;
			s80 -= digit80;

			s64 *= 16;
			s80 *= 16;
		}

#ifdef __clang__
		printf("%d;%d;(%A);(%LA);(%lX);(%llX)\n",
#else
		printf("%d;%d;(%A);(%LA);(%lX);(%lX)\n",
#endif
			start, count,
			x64, x80,
			(uint64_t)(x64 * pow(16, count)), (uint64_t)(x80 * powl(16, count))
		);
	}
}

void prec_64(int start, int step) {
	f64_t sum_count;
	f64_t sum_start;
	f64_t sum_start_it;
	int digit;
	int count;

	printf("#;Count OK;SUM<64>*2^32\n");

	for (; start != INT_MAX; start += step) {
		sum_start = sum_start_it = pi_bbp_sumd(start);
		
		/* Skip trivial digit */
		digit = (int)fmod64(sum_start_it, 16);
		sum_start_it -= digit;
		sum_start_it *= 16;

		for (count = 1; count < 16; ++count) {
			digit = (int)fmod64(sum_start_it, 16);
			sum_start_it -= digit;
			sum_start_it *= 16;
			
			sum_count = pi_bbp_sumd(start + count);
			if (digit != (int)fmod64(sum_count, 16))
				break;
		}

#ifdef __clang__
		printf("%d;%d;%llX\n",
#else
		printf("%d;%d;%lX\n",
#endif
			start, count, (uint64_t)(sum_start * pow(16, 8))
		);

		if (step > 100)
			fflush(stdout);
	}
}

void prec_80(int start, int step) {
	f80_t sum_count;
	f80_t sum_start;
	f80_t sum_start_it;
	int digit;
	int count;

	printf("#;Count OK;SUM<80>*2^32\n");

	for (; start != INT_MAX; start += step) {
		sum_start = sum_start_it = pi_bbp_sumld(start);
		
		/* Skip trivial digit */
		digit = (int)fmod80(sum_start_it, 16);
		sum_start_it -= digit;
		sum_start_it *= 16;

		for (count = 1; count < 16; ++count) {
			digit = (int)fmod80(sum_start_it, 16);
			sum_start_it -= digit;
			sum_start_it *= 16;
			
			sum_count = pi_bbp_sumld(start + count);
			if (digit != (int)fmod80(sum_count, 16))
				break;
		}

#ifdef __clang__
		printf("%d;%d;%llX\n",
#else
		printf("%d;%d;%lX\n",
#endif
			start, count, (uint64_t)(sum_start * powl(16, 8))
		);

		if (step > 100)
			fflush(stdout);
	}
}
#endif
