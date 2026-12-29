#ifndef SYNCHRO_H
#define SYNCHRO_H

#include "queue.h"
#include <pthread.h>
#include <stdbool.h>

typedef struct {
  bool stop;
  pthread_cond_t ready;
  pthread_mutex_t mutex;
  uint16_t missed_messages; // 65535 limit Stays at limit when saturation is reached
  bool saturated;
  queue_buffer_t queue;
}synchro_thread_state_t;

typedef enum {
  SYNCHRO_OK,
  SYNCHRO_ERROR,
}synchro_status_t;

synchro_status_t synchro_init(synchro_thread_state_t * thread_state);
synchro_status_t synchro_destroy(synchro_thread_state_t * thread_state);

#endif
