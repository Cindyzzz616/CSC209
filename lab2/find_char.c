#include <stdio.h>

/* Return a pointer to the first occurrence of the character c 
 * in the string str.
 * If c is given a '\0' then return a pointer to the terminator.
 * Return NULL if str is NULL or the character is not found.
 */

char *find_char(const char *str, char c) {
	if (str == NULL) {
		return NULL;
	}
	for (int i = 0; ; i++) {
		if (str[i] == c) {
			return &str[i];
		}
		if (str[i] == '\0') {
			return NULL;
		}
	}

}


void test_fc(const char *str, char c) {
    if(str == NULL) {
    	if(find_char(str, c) == NULL) {
	    printf("When str is NULL, find_char returns NULL\n");
	} else {
	    printf("ERROR: When str is NULL, find_char does not return NULL\n");
	}
    } else {
    	char *ptr = find_char(str, c);
	if(ptr == NULL) {
	    printf("%c not found in %s\n", c, str);
	} else {
    	    printf("str: %s, c: %c -> return points to %c, and ptr is %p\n", 
		    str, c, *ptr, ptr);
	}
    }
}

int main(int argc, char **argv) {
    
    char *test_str = "Hello";

    test_fc(test_str, 'e');
    test_fc(test_str, 'o');
    test_fc(test_str, 'r');
    test_fc(test_str, '\0');

    test_fc(NULL, 'e');

    return 0;

}
