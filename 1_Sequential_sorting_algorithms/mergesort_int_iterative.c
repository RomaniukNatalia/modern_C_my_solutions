#include "mergesort_int_iterative.h"

/*  Mergesort: Use merge() to sort an array of size n.  */
void mergesort_for_any_size(int key[], int sz){
  printf("\nPower decomposition:\n %d = ", sz);
  int decomp[sz];
  power_decomposition(sz, decomp);
  int i = 0;
  while(decomp[i] != 0){
    printf("%d", decomp[i]);
    if(decomp[i + 1] == 0)
       printf("\n");
    else
       printf(" + ");
    i++;
  }
  /*Consider the array key[] as a collection of subarrays of sizes decomp[j]
  that are powers of 2, and sort these subarrays*/
  int j = 0, k = 0;
  while(*(decomp + j) != 0){
     mergesort(key + k, *(decomp + j));/*mergesort(&key[j], decomp[j]);*/
     k += *(decomp + j);
     j++;
  }
  printf("\nAfter mergesort the subarrays:\n");
  wrt(key, sz);
  //==============
  j = 1;
  int new_size = *(decomp);
  while(*(decomp + j) != 0){
    k = new_size;
    new_size += *(decomp + j);
    int *v = calloc(new_size, sizeof(int));
    assert(v != NULL);
    merge(key, key + k, v, k, *(decomp + j));
    for(int m = 0; m < new_size; m++)
        key[m] = v[m];
    free(v);
    printf("\nAfter merge of the sorted subarrays on the iteration step %d:\n", j);
    wrt(key, sz);
    j++;
  }
}

//Mergesort: Use merge() to sort an array of size n, where n is a power of 2
void mergesort(int key[], int n){/*a power of 2*/
  int j, k, m, *w;
  for(m = 1; m < n; m *= 2) /*  m is a power of 2*/
    ;
  if(n < m){
     printf("ERROR: Array size not a power of 2 - bye!\n");
     exit(1);
  }
  w = calloc(n, sizeof(int));  /*allocate workspace  */
  assert(w != NULL);  /* check that calloc() worked  */
  for(k = 1; k < n; k *= 2){
    for(j = 0; j < n - k; j += 2 * k)
      merge(key + j, key + j + k, w + j, k, k);//Merge two subarrays of key[] into a subarray of w[]
    for(j = 0; j < n; j++)
        key[j] = w[j]; /*  write  w  back  into  key  */
  }
  free(w);             /*  free  the  workspace  */
}

//Merge  a[]  of  size   m  and  b[]  of  size   n  into  c[]  
void merge(int a[], int b[], int c[], int m, int n){/*a and b same size*/
  int i, j, k;

  i = j = k = 0;
  while(i < m && j < n)
    if(a[i] < b[j])
      c[k++] = a[i++];
    else
      c[k++] = b[j++];
  while(i < m)  /*  Pick up any remainder */
    c[k++] = a[i++];
  while(j < n)
    c[k++] = b[j++];
}

//Decompose the any positive integer into a sum of powers of 2 (27 = 16 + 8 + 2 + 1, 31 = 16 + 8 + 4 + 2 + 1)
void power_decomposition(int pow, int decomp[]){
  int m, i = 0, sum = 0, *decomp0;
  decomp0 = calloc(pow, sizeof(int));
  assert(decomp0 != NULL);
  for(int k = 0; k < pow; ++k)
    decomp0[k] = 0;
  while(pow - sum > 1){
    for(m = 1; m <= pow - sum; m *= 2); /*  m is a power of 2*/
    if(m/2 != 1 && m != pow)
        m /= 2;
    decomp0[i] = m;
    sum += m;
    i++;
  }
  if(pow - sum == 1){
    decomp0[i] = 1;
    i++;
  }else if(pow - sum == 3){
    decomp0[i] = 2;
    decomp0[i + 1] = 1;
    i += 2;
  }
  for(int k = 0; k < pow; ++k){
    decomp[k] = decomp0[k];
  }
  free(decomp0);
}

//Write the array key[] of size sz
void wrt(int key[], int sz){
  int i;
  for(i = 0; i < sz; ++i)
     printf("%4d%s", key[i], ((i < sz - 1) ? " " : "\n "));
}

int main(void){
  int size, key[] = {4, 3, 1, 67, 55, 8, 0, 4, -5, 37, 7, 4, 2, 9, 1, -1,6,22,21,10,6,5,4,3,2,1,9,-8,3,-10,1};
  size = sizeof(key)/sizeof(int);  /*  the  size of key[]  */
  //printf("\nsize = %d\n", size);
  const int sz = size;
  printf("\nBefore mergesort:\n");
  wrt(key, sz);
  mergesort_for_any_size(key, sz);
  printf("\nAfter mergesort:\n");
  wrt(key, sz);
  return 0;
}
