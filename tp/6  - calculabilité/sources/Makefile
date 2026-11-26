CC = gcc
CFLAGS = -g -Wall -Wextra
DEPS = sat.h
OBJ = dpll.o sat.o

all: dpll triplage

%.o: %.c $(DEPS)
	$(CC) $(CFLAGS) -c -o $@ $<

dpll: $(OBJ)
	$(CC) $(CFLAGS) -o $@ $^
	./dpll

triplage: triplage.ml
	ocamlc -g triplage.ml -o triplage

.PHONY: clean

clean:
	rm -f *.o
	rm -f *.cmo *.cmi
