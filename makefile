CC = gcc
reqs = parser.c card.h my_strsep.c my_strsep.h search.c
files = parser.c my_strsep.c search.c

all: $(reqs) comp

comp: $(reqs)
	$(CC) -g -std=gnu11 parser.c my_strsep.c -o parser
	$(CC) -g -std=gnu11 search.c -o search

test: $(reqs) comp
	./parser hscards-small.csv
	./search < input.txt

vgdb: $(reqs) comp
	valgrind --vgdb=yes --vgdb-error=0 --leak-check=full -s ./parser

memcheck: $(reqs) comp
	valgrind --error-exitcode=1 --leak-check=full --track-origins=yes ./search

.PHONY: clean
clean:
	rm -f *.o parser search cards.bin index.bin