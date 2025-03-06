#include "mergesort_generic_iterative.h"

// Mergesort: Use merge() to sort an array of size n.  
void mergesort_for_any_size(DATA key[], size_t sz, int (*cmp)(const DATA, const DATA)) {
  size_t decomp[sz];
  power_decomposition(sz, decomp);
  /*Consider the array key[] as a collection of subarrays of sizes decomp[j]
  that are powers of 2, and sort these subarrays*/
  size_t j = 0, k = 0;
  while(*(decomp + j) != 0){
     mergesort(key + k, *(decomp + j), cmp);/*mergesort(&key[j], decomp[j]);*/
     k += *(decomp + j);
     j++;
  }
   // Merge the sorted subarrays
  j = 1;
  size_t new_size = *(decomp);
  while(*(decomp + j) != 0){
    k = new_size;
    new_size += *(decomp + j);
    //int *v = calloc(new_size, sizeof(int));
    //char **v = calloc(new_size, sizeof(char *));
    DATA *v = calloc(new_size, sizeof(DATA));
    assert(v != NULL);
    merge(key, key + k, v, k, *(decomp + j), cmp);
    for(size_t m = 0; m < new_size; m++)
        key[m] = v[m];
    free(v);
    j++;
  }
}

//Mergesort: Use merge() to sort an array of size n, where n is a power of 2
void mergesort(DATA key[], size_t n, int (*cmp)(const DATA, const DATA)){/*a power of 2*/
  size_t j, k, m;
  DATA *w;
  for(m = 1; m < n; m *= 2) /*  m is a power of 2*/
    ;
  if(n < m){
     printf("ERROR: Array size not a power of 2 - bye!\n");
     exit(1);
  }
  w = calloc(n, sizeof(DATA));  /*allocate workspace  */
  assert(w != NULL);  /* check that calloc() worked  */
  for(k = 1; k < n; k *= 2){
    for(j = 0; j < n - k; j += 2 * k)
      merge(key + j, key + j + k, w + j, k, k, cmp);//Merge two subarrays of key[] into a subarray of w[]
    for(j = 0; j < n; j++)
        key[j] = w[j]; /*  write  w  back  into  key  */
  }
  free(w);             /*  free  the  workspace  */
}

//Merge  a[]  of  size   m  and  b[]  of  size   n  into  c[]  
void merge(DATA a[], DATA b[], DATA c[], size_t m, size_t n, int (*cmp)(const DATA, const DATA)){/*a and b same size*/
  size_t i, j, k;
  i = j = k = 0;
  while(i < m && j < n)
    //if(a[i] < b[j])
    if(cmp(a[i], b[j]) < 0)
      c[k++] = a[i++];
    else
      c[k++] = b[j++];
  while(i < m)  /*  Pick up any remainder */
    c[k++] = a[i++];
  while(j < n)
    c[k++] = b[j++];
}

//Decompose the any positive integer into a sum of powers of 2 (27 = 16 + 8 + 2 + 1, 31 = 16 + 8 + 4 + 2 + 1)
void power_decomposition(size_t pow, size_t decomp[]){
  size_t m, i = 0, sum = 0, *decomp0;
  decomp0 = calloc(pow, sizeof(size_t));
  assert(decomp0 != NULL);
  for(size_t k = 0; k < pow; ++k)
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
  for(size_t k = 0; k < pow; ++k){
    decomp[k] = decomp0[k];
  }
  free(decomp0);
}

// Function to write an integer array
void wrt_int(int key[], size_t sz) {
    for (size_t i = 0; i < sz; ++i) {
        printf("%4d%s", key[i], ((i < sz - 1) ? " " : "\n"));
    }
}

// Function to write a string array
void wrt_charptr(char* key[], size_t sz) {
    for (size_t i = 0; i < sz; ++i) {
        printf("%s%s", key[i], ((i < sz - 1) ? " " : "\n"));
    }
}

// Function to compare integers
int cmp_int(const int a, const int b) {
    return a - b;
}
int cmp_int2(const void *a, const void *b) {
    const int *intA = (const int *)a;
    const int *intB = (const int *)b;
    return *intA - *intB;
}

//Function to compare strings
int cmp_charptr(const char* a, const char* b) {
    return strcmp(a, b);
}
int cmp_charptr2(const void *a, const void *b) {
    const char **strA = (const char **)a;
    const char **strB = (const char **)b;
    return strcmp(*strA, *strB);
}

// int main(void){
//   size_t size;
//   //DATA key[] = {4, 3, 1, 67, 55, 8, 0, 4, -5, 37, 7, 4, 2, 9, 1, -1,6,22,21,10,6,5,4,3,2,1,9,-8,3,-10,1};
//   DATA key[] = {9, 3, 1, 7, 4, 6, 8, 2, 5, 0};
//   size = sizeof(key)/sizeof(int);  /*  the  size of key[]  */
//   printf("\nsize = %ld\n", size);
//   const int sz = size;
//   printf("\nBefore mergesort:\n");
//   wrt_int(key, sz);
//   mergesort_for_any_size(key, sz, cmp_int);
//   printf("\nAfter mergesort:\n");
//   wrt_int(key, sz);

//   //DATA key2[] = {"dog", "cat", "bird", "fish", "tiger","elephant", "ant", "zebra", "lion",  "bear"};
//   // DATA key2[] = {"orange","apple",  "banana", "kiwi", "grape", "pear", "mango", "blueberry", "strawberry", "peach", "pineapple", "papaya", "plum", "cherry", "blackberry"};
//   // size_t size = sizeof(key2)/sizeof(char *);  /*  the  size of key2[]  */
//   // printf("\nsize = %ld\n", size);
//   // const int sz2 = size;
//   // printf("\nBefore mergesort:\n");
//   // wrt_charptr(key2, sz2);
//   // mergesort_for_any_size(key2, size, (int (*)(const DATA, const DATA)) cmp_charptr);
//   // printf("\nAfter mergesort:\n");
//   // wrt_charptr(key2, sz2);

//   return 0;
// }
