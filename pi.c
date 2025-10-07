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
#endif

double exp_mod(uint64_t b, uint64_t e, uint64_t m);
double pi_bbp_sum(uint64_t p);
double pi_bbp_sum_arg(double k, uint64_t p);
double pi_bbp_sum_arg_part(double k, double n, double d);
double pi_bbp_sum_arg_part_mod(uint64_t k, uint64_t n, uint64_t d, uint64_t p);

unsigned char pi_byte_at(unsigned int n) {
    double d = pi_bbp_sum(2u * n + 1u);
    return (uint8_t)(d * 16);
}

double pi_bbp_sum_arg_part(double k, double n, double d) {
	return n/(8.0*k+d);
}

double exp_mod(uint64_t b, uint64_t e, uint64_t m) {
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

double pi_bbp_sum_arg_part_mod(uint64_t k, uint64_t n, uint64_t d, uint64_t p) {
	double k8 = 8*k;
	double k8_d = k8 + d;
	double n_mod = fmod(n, k8_d);

	double num = 16 * fmod(n_mod * exp_mod(16, p - k - 1, k8_d), k8_d);

	return num / k8_d;
}

double pi_bbp_sum_arg(double k, uint64_t p) {
	if (k >= p)
    	return pow(16.0, p-k)*( pi_bbp_sum_arg_part(k, 4.0, 1.0)
				- pi_bbp_sum_arg_part(k, 2.0, 4.0)
				- pi_bbp_sum_arg_part(k, 1.0, 5.0)
				- pi_bbp_sum_arg_part(k, 1.0, 6.0) );

  return pi_bbp_sum_arg_part_mod(k, 4, 1, p) 
	  - pi_bbp_sum_arg_part_mod(k, 2, 4, p) 
	  - pi_bbp_sum_arg_part_mod(k, 1, 5, p) 
	  - pi_bbp_sum_arg_part_mod(k, 1, 6, p);
}


double pi_bbp_sum(uint64_t p) {
	double sum = 0.0;
	double sum_next = 0.0;
	double sum_part = 0.0;
	double k = 0.0;

	for (k = 0.0; k <= UINT64_MAX / 8 - 1; k += 1) {
    	sum_part = fmod(pi_bbp_sum_arg(k, p), 16.0);
		sum_next = sum + sum_part;

    	if (fabs(sum_next - sum ) < 1e-17)
      		break;

    	sum = sum + sum_part;
	}

  	sum = fmod(sum, 16);

	if (sum < 0) sum += 16;

	return sum;
}

#ifdef DEBUG
void pi_test_math(const char* what, char **args) {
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
	if (!strcmp(what, "sum_arg_part_mod")) {
		printf("sum_arg_part_mod(k = %s, n = %s, d = %s, p = %s) = %g\n",
			args[0], args[1], args[2], args[3],
			pi_bbp_sum_arg_part_mod(
				atoi(args[0]), atoi(args[1]), atoi(args[2]), atoi(args[3])
			)
		);
		return;
	}
	if (!strcmp(what, "sum")) {
		printf("sum(p = %s) = %g\n",
			args[0], pi_bbp_sum(atoi(args[0]))
		);
	}
	if (!strcmp(what, "byte_at")) {
		printf("byte_at(p = %s) = %-2X\n",
			args[0], pi_byte_at(atoi(args[0]))
		);
	}
}
#endif
