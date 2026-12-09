.PHONY: clean mrproper
CC = gcc
CFLAGS = -g -Wall -Wextra -fsanitize=address

all: coloration


graphe.o : graphe.c graphe.h
	$(CC) $(CFLAGS) -c graphe.c


coloration: coloration.c graphe.o
	$(CC) $(CFLAGS) -o $@ graphe.o $@.c


clean:
	rm -f coloration
	rm -f *.o
	rm -f *.h.gch


mrproper:
	rm -f coloration
	rm -f *.o
	rm -f *.pdf
	rm -f *.dot