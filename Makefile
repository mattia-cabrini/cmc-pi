all:
	gcc -std=c89 *.c -o2 -lm -o cmc-pi

debug:
	gcc -std=c89 -DDEBUG *.c -o0 -g -lm -o cmc-pi
