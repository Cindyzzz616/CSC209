CC = gcc
CFLAGS = -Wall -Werror -g

all: print_ftree ftree_save ftree_diff

print_ftree: print_ftree.o ftree.o snapshot.o
	$(CC) $(CFLAGS) -o print_ftree print_ftree.o ftree.o snapshot.o

ftree_save: ftree_save.o ftree.o snapshot.o
	$(CC) $(CFLAGS) -o ftree_save ftree_save.o ftree.o snapshot.o

ftree_diff: ftree_diff.o ftree.o diff.o snapshot.o
	$(CC) $(CFLAGS) -o ftree_diff ftree_diff.o ftree.o diff.o snapshot.o

print_ftree.o: print_ftree.c ftree.h snapshot.h
	$(CC) $(CFLAGS) -c print_ftree.c

ftree_save.o: ftree_save.c ftree.h snapshot.h
	$(CC) $(CFLAGS) -c ftree_save.c

ftree_diff.o: ftree_diff.c ftree.h diff.h snapshot.h
	$(CC) $(CFLAGS) -c ftree_diff.c

ftree.o: ftree.c ftree.h
	$(CC) $(CFLAGS) -c ftree.c

diff.o: diff.c diff.h ftree.h
	$(CC) $(CFLAGS) -c diff.c

snapshot.o: snapshot.c snapshot.h ftree.h
	$(CC) $(CFLAGS) -c snapshot.c

clean:
	rm -f *.o print_ftree ftree_save ftree_diff

.PHONY: all clean