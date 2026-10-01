#ifndef ENTROPY_FUNCTIONS_H
#define ENTROPY_FUNCTIONS_H

/*
 * Computes the Shannon entropy of filename, in bits per byte.
 *
 * Reads the file once to build a 256-entry frequency table, then computes
 *   H = - sum (p_i * log2(p_i))
 * over each byte value i with freq[i] > 0, where p_i = freq[i] / total_bytes.
 *
 * A file that uses very few distinct byte values (e.g. mostly zeros, or
 * plain ASCII text) has low entropy. A file whose bytes are close to
 * uniformly distributed over all 256 values (e.g. compressed or encrypted
 * data) has entropy close to 8.0.
 *
 * Returns H (a value between 0.0 and 8.0), 0.0 for an empty file, or -1.0 if
 * the file could not be opened.
 * 
 * Do not modify this file
 */
double compute_entropy(const char *filename);

#endif
