#ifndef QUEUE_H
#define QUEUE_H

#include "protocol.h"
#define SIZE_MAX_QUEUE 10

typedef struct {
  uint8_t head,tail,count;
  frame_t array[SIZE_MAX_QUEUE];
}queue_buffer_t;

typedef enum {
  QUEUE_FULL,
  QUEUE_EMPTY,
  QUEUE_OK,
}queue_status_t;

void queue_init(queue_buffer_t * queue);
queue_status_t queue_put(queue_buffer_t * queue, const frame_t * received);
queue_status_t queue_get(queue_buffer_t * queue, frame_t * to_send);
#endif
