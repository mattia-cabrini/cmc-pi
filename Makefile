all:
	gcc -std=c89 -Wall -Wextra -Werror *.c -o2 -lm -o cmc-pi

debug:
	gcc -std=c89 -Wall -Wextra -Werror -DDEBUG *.c -o0 -g -lm -o cmc-pi-dbg
