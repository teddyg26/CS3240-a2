CC = gcc
reqs = parser.c card.h my_strsep.c my_strsep.h search.c

all: $(reqs)
	$(CC) -g -std=gnu11 -Wall -Werror parser.c my_strsep.c -o parser
	./parser hscards-small.csv

comp: $(reqs)
	$(CC) -g -std=gnu11 parser.c my_strsep.c search.c -o parser
	$(CC) -g -std=gnu11 parser.c my_strsep.c search.c -o search

# vgdb: $(reqs)
# 	gdb ./parser
# 	target remote | vgdb

vgdb: $(reqs)
	valgrind --vgdb=yes --vgdb-error=0 --leak-check=full -s ./parser hscards-small.csv

memcheck: $(reqs)
	$(CC) -g -std=gnu11 parser.c my_strsep.c -o parser
	valgrind --error-exitcode=1 --leak-check=full --track-origins=yes ./parser hscards-small.csv

.PHONY: clean
clean:
	rm -f *.o parser search cards.bin index.bin