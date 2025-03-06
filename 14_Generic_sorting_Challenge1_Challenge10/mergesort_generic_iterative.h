#ifndef MERGESORT_GENERIC_ITERATIVE_H
#define MERGESORT_GENERIC_ITERATIVE_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#include "typedef_DATA.h"
//typedef int DATA;
//typedef char* DATA;

// Merges two sorted arrays
void merge(DATA a[], DATA b[], DATA c[], size_t m, size_t n, int (*cmp)(const DATA, const DATA));
// Sorts the array using mergesort algorithm
void mergesort(DATA key[], size_t n, int (*cmp)(const DATA, const DATA));
// Sorts the array using mergesort algorithm for any size
void mergesort_for_any_size(DATA key[], size_t sz, int (*cmp)(const DATA, const DATA));
// Power decomposition of a number
void power_decomposition(size_t pow, size_t decomp[]);
// Function to write an integer array
void wrt_int(int key[], size_t sz); 
// Function to write a string array
void wrt_charptr(char* key[], size_t sz);
// Compare integers
int cmp_int(const int a, const int b);
int cmp_int2(const void *a, const void *b);
// Compare strings
int cmp_charptr(const char* a, const char* b);
int cmp_charptr2(const void *a, const void *b);

#endif