CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g

operations: main.o utility.o operations.o
		$(CC) $(CFLAGS) -o operations main.o utility.o operations.o

main.o: src/main.c src/utility.h src/operations.h
		$(CC) $(CFLAGS) -c src/main.c -o main.o

utility.o: src/utility.c src/utility.h
		$(CC) $(CFLAGS) -c src/utility.c -o utility.o

operations.o: src/operations.c src/operations.h
		$(CC) $(CFLAGS) -c src/operations.c -o operations.o

clean:
		rm -f *.o operations