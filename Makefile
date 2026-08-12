CC = gcc

all: UCRE

UCRE: main.c
	$(CC) main.c -o UCRE

clean:
	rm -f UCRE
