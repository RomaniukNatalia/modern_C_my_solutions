#ifndef MERGESORT_INT_ITERATIVE_H   
#define MERGESORT_INT_ITERATIVE_H

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

void merge(int a[], int b[], int c[], int m, int n);
void wrt(int key[], int sz) ;
void power_decomposition(int pow, int decomp[]);
void mergesort_for_any_size(int key[], int sz);
void mergesort(int key[], int sz);

#endif