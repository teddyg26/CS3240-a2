CC = gcc
reqs = parser.c card.h my_strsep.c my_strsep.h search.c
files = parser.c my_strsep.c search.c

comp: $(reqs)
	$(CC) -g -std=gnu11 parser.c my_strsep.c -o parser
	$(CC) -g -std=gnu11 search.c -o search

test: comp
	./parser hscards-small.csv
	./search < input.txt

vgdb: comp
	@if [ -z "$(PROG)" ]; then \
		echo "Usage: make vgdb PROG=parser|search"; exit 1; \
	fi
	valgrind --vgdb=yes --vgdb-error=0 --leak-check=full -s ./$(PROG)

memcheck: comp
	@if [ -z "$(PROG)" ]; then \
		echo "Usage: make memcheck PROG=parser|search"; exit 1; \
	fi
	valgrind --error-exitcode=1 --leak-check=full --track-origins=yes ./$(PROG)

memparser:
	$(MAKE) memcheck PROG="parser hscards-small.csv"

memsearch:
	$(MAKE) memcheck PROG="search < input.txt"

.PHONY: clean
clean:
	rm -f *.o parser search cards.bin index.bin