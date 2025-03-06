#ifndef QUICKSORT_GENERIC_RECURSIVE_H
#define QUICKSORT_GENERIC_RECURSIVE_H

#include <stdio.h>
#include <stdlib.h> 
#include <string.h>
#include <assert.h>
#include "mergesort_generic_iterative.h"

//typedef int DATA;
//typedef char *DATA;

// Sorts the array using quicksort algorithm
void quicksort(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA));
// Partitions the array
size_t partition(DATA arr[], size_t low, size_t high, int (*cmp)(const DATA, const DATA));

#endif