#include "synchro.h"
#include <assert.h>

synchro_status_t synchro_init(synchro_thread_state_t * thread_state){
  assert(thread_state != NULL);

  thread_state->stop = false;
  thread_state->saturated = false;
  thread_state->missed_messages = false;

  if( pthread_mutex_init(&(thread_state->mutex),NULL) != 0 ){ // Always returns 0
    return SYNCHRO_ERROR;
  }

  if( pthread_cond_init(&(thread_state->ready),NULL) != 0 ){ // Returns 0 when OK and non-zero error code on error
    pthread_mutex_destroy(&(thread_state->mutex));
    return SYNCHRO_ERROR;
  }

  queue_init(&(thread_state->queue));

  return SYNCHRO_OK;
}

synchro_status_t synchro_destroy(synchro_thread_state_t * thread_state){
  assert(thread_state != NULL);

  if( pthread_mutex_destroy( &(thread_state->mutex) ) != 0 ){ // Always returns 0
    return SYNCHRO_ERROR;
  }

  if( pthread_cond_destroy( &(thread_state->ready) ) != 0 ){ // Returns 0 when OK and non-zero error code on error
    return SYNCHRO_ERROR;
  }

  return SYNCHRO_OK;
}
/*
typedef struct {
  bool stop;
  pthread_cond_t ready;
  pthread_mutex_t mutex;
  uint16_t missed_messages; // 65535 limit Stays at limit when saturation is reached
  bool satured;
  queue_buffer_t queue;
}synchro_thread_state_t;
*/
