all:
	gcc -std=c99 -Wall -Wextra -Werror *.c -o2 -lm -lquadmath -o cmc-pi

debug:
	gcc -std=c99 -Wall -Wextra -Werror -DDEBUG *.c -o0 -g -lm -lquadmath -o cmc-pi-dbg
