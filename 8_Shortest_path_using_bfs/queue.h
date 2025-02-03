#ifndef QUEUE_H
#define QUEUE_H

#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <stdbool.h>
#include <limits.h>

#define EMPTY 0
#define FULL 10000

typedef unsigned int data;
//typedef enum{false, true} boolean;

struct elem{    /*an element in the queue*/
    data d;
    struct elem *next;
    
};

typedef struct elem elem;

struct queue{   
    int cnt;     /*a count of the stack*/
    elem *front;   /*ptr to the front element*/
    elem *rear;   /*ptr to the rear element*/    
};

typedef struct queue queue;

typedef struct {
    data *array;
    int size;
} data_array;

void initialize(queue *q);
void enqueue(data d, queue *q);
data dequeue(queue *q);
data front(const queue *q);
bool empty(const queue *q);
bool full(const queue *q);
queue data_to_queue(data d[], int n);
data_array queue_to_data(queue q);

#endif