#ifndef MERGESORT_STRING_ITERATIVE_H
#define MERGESORT_STRING_ITERATIVE_H

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

void merge(char *a[], char *b[], char *c[], int m, int n);
void mergesort_for_any_size(char *key[], int sz);
void mergesort(char *key[], int n);
void power_decomposition(int pow, int decomp[]);
void wrt(char *key[], int sz);

#endif