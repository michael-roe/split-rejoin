
all: rejoin split

rejoin: rejoin.o
	gcc -o rejoin rejoin.o

rejoin.o: rejoin.c
	gcc -c rejoin.c

split: split.o
	gcc -o split split.o

split.o: split.c
	gcc -c split.c
