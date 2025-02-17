#ifndef QUICKSORT_STRING_RECURSIVE_H
#define QUICKSORT_STRING_RECURSIVE_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mergesort_string_iterative.h"

// Comparison function for sorting strings
int compare_strings(const void *a, const void *b);

// Quicksort function for an array of strings
void quicksort_strings(char **array, int left, int right);
 
#endif
