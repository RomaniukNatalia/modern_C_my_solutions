#include "queue.h"

void initialize(queue *q){
    q -> cnt = 0;
    q -> front = NULL;
    q -> rear = NULL;
}

data dequeue(queue *q){
    if (q->cnt == 0) {
        fprintf(stderr, "Queue is empty, cannot dequeue.\n");
        exit(EXIT_FAILURE);
    }
    data d;
    elem *p;
    d = q -> front -> d;
    p = q -> front;
    q -> front = q -> front -> next;
    q -> cnt--;
    free(p);
    return d;
}

void enqueue(data d, queue *q){
  elem *p;
  p = malloc(sizeof(elem));
  p -> d = d;
  p -> next = NULL;
  if(!empty(q)){
    q -> rear -> next = p;
    q -> rear = p;
  }else{
    q -> front = q -> rear = p;
  }
  q -> cnt++;
}

data front(const queue *q){
    if (empty(q)) {
        fprintf(stderr, "Queue is empty, cannot access front element.\n");
        exit(EXIT_FAILURE);
    }
    return (q->front->d);
}


bool empty(const queue *q){
  return((bool)(q -> cnt == EMPTY));
}

bool full(const queue *q){
  return  ((bool)(q -> cnt == FULL));
}

/*The function that use the elements in the array to build a queue that gets returned*/
queue data_to_queue(data d[], int n){
  queue a;
  initialize(&a);
  for(int i = 0; i < n; i++){
    if (!full(&a)) {
      enqueue(d[i], &a);
    }else{
      break;
    }
  }
  return a;
}

/*The function that builds a data array out of the values found in the queue*/
data_array queue_to_data(queue q) {
    data_array result;
    result.size = q.cnt;
    result.array = malloc(q.cnt * sizeof(data));
    int i = 0;
    while (!empty(&q)) {
        result.array[i] = dequeue(&q);
        i++;
    }
    return result;
}

