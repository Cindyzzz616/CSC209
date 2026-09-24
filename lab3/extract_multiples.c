#include <stdio.h>
#include <stdlib.h>

/*
 * Scan arr (length n) for elements that are evenly divisible by divisor.
 * Out will point to an array of the elements of arr that are evenly 
 * divisible by divisor, * in the same order that they appear in arr.
 * Return the number of elements in the array pointed to by out.
 *
 * Do not allocate any more memory than necessary.
 */
int extract_multiples(int *arr, int n, int divisor, int **out) {
   // TODO: complete this function
   int count = 0;

    for (int i = 0; i < n; i++) {
        if (arr[i] % divisor == 0) {
            count++;
        }
    }

    *out = malloc(count * sizeof(int));

    int output_index = 0;
    for (int i = 0; i < n; i++) {
        if (arr[i] % divisor == 0) {
            (*out)[output_index] = arr[i];
            output_index++;
        }
    }

    return count;

}

/* Build a dynamically allocated array of ints from an array of strings,
   as in split_array.c's build_array. */
int *build_array(char **strs, int size) {
    int *arr = malloc(sizeof(int) * size);
    for (int i = 0; i < size; i++) {
        arr[i] = strtol(strs[i], NULL, 10);
    }
    return arr;
}

int main(int argc, char **argv) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s divisor num1 [num2 ...]\n", argv[0]);
        exit(1);
    }

    int divisor = strtol(argv[1], NULL, 10);
    int n = argc - 2;
    int *full_array = build_array(&argv[2], n);

    int *multiples;
    int count = extract_multiples(full_array, n, divisor, &multiples);

    printf("Multiples of %d:\n", divisor);
    for (int i = 0; i < count; i++) {
        printf("%d ", multiples[i]);
    }
    printf("\n");

    free(full_array);
    free(multiples);
    return 0;
}
