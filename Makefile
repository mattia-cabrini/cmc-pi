all:
	gcc -std=c89 *.c -o2 -lm -o pi-search

debug:
	gcc -std=c89 -DDEBUG *.c -o0 -g -lm -o pi-search
