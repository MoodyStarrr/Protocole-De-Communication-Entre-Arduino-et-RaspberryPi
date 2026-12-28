#include "queue.h"
#include <string.h>
#include <assert.h>

void queue_init(queue_buffer_t * queue){
  assert(queue != NULL);
  queue->head = queue->tail = queue->count = 0;
  memset(&(queue->array),0,sizeof(queue->array));
}

queue_status_t queue_put(queue_buffer_t * queue, const frame_t * received){
  assert(queue != NULL);
  assert(received != NULL);

  if( queue->count < SIZE_MAX_QUEUE ){
    queue->array[queue->head] = *(received);
    queue->head = (queue->head + 1)%SIZE_MAX_QUEUE;
    queue->count++;
    return QUEUE_OK;
  }
  return QUEUE_FULL;
}

queue_status_t queue_get(queue_buffer_t * queue, frame_t * to_send){
  assert(queue != NULL);
  assert(to_send != NULL);

  if( queue->count == 0)
    return QUEUE_EMPTY;
  *to_send = (queue->array[queue->tail]);
  queue->tail = (queue->tail + 1)%SIZE_MAX_QUEUE;
  queue->count--;
  return QUEUE_OK;
}
