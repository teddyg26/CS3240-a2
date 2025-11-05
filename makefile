CC = gcc
CFLAGS = -g -std=gnu11
OBJ = my_strsep.o card.o print_card.o
# TODO: Automatically handle dependencies?

all: parser search

parser: parser.o $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

search: search.o $(OBJ)
	$(CC) $(CFLAGS) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $<


test: parser search
	./parser hscards-small.csv
	./search < input.txt

vgdb: 
	@if [ -z "$(PROG)" ]; then \
		echo "Usage: make vgdb PROG=parser|search"; exit 1; \
	fi
	valgrind --vgdb=yes --vgdb-error=0 --leak-check=full -s ./$(PROG)

memcheck: 
	@if [ -z "$(PROG)" ]; then \
		echo "Usage: make memcheck PROG=parser|search"; exit 1; \
	fi
	valgrind --error-exitcode=1 --leak-check=full --track-origins=yes ./$(PROG)

memparser: parser
	$(MAKE) memcheck PROG="parser hscards-small.csv"

memsearch: search
	$(MAKE) memcheck PROG="search < input.txt"

.PHONY: clean
clean:
	rm -f *.o parser search cards.bin index.bin