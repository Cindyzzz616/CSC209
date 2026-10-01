# make with no arguments will evaluate the first rule

all: magic findstrings hexdump entropy test_magic test_findstrings test_entropy generate

# When you type "make magic" the make program looks for a makefile rule that
# starts with magic and evaluates the rule.  If none of the source files have
# changed since the last time that the executable was created then nothing 
# will happen because the executable file is up to date.

magic: magic.c magic_functions.c magic_functions.h
	gcc -Wall -Werror -g -o magic magic.c magic_functions.c

findstrings: findstrings.c findstrings_functions.c findstrings_functions.h
	gcc -Wall -Werror -g -o findstrings findstrings.c findstrings_functions.c

entropy: entropy.c entropy_functions.c entropy_functions.h
	gcc -Wall -Werror -g -o entropy entropy.c entropy_functions.c -lm

test_magic: test_magic.c magic_functions.c magic_functions.h test_helpers.c test_helpers.h
	gcc -Wall -Werror -g -o test_magic test_magic.c magic_functions.c test_helpers.c 

test_findstrings: test_findstrings.c findstrings_functions.c findstrings_functions.h test_helpers.c test_helpers.h
	gcc -Wall -Werror -g -o test_findstrings test_findstrings.c findstrings_functions.c test_helpers.c

test_entropy: test_entropy.c entropy_functions.c test_helpers.c entropy_functions.h test_helpers.h
	gcc -Wall -Werror -g -o test_entropy test_entropy.c entropy_functions.c -lm test_helpers.c

hexdump: hexdump.c hexdump_functions.c hexdump_functions.h
	gcc -Wall -Werror -g -o hexdump hexdump.c hexdump_functions.c

generate: generate_test_file.c test_helpers.c test_helpers.h 
	gcc -Wall -Werror -g -o generate generate_test_file.c test_helpers.c

clean:
	rm -f magic findstrings hexdump entropy test_magic test_findstrings test_entropy generate
