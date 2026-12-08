#include "shared_memory.h"
#include <stdio.h>
#include <string.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define IPC_RESULT_ERROR -1

static int get_shared_block(const char* filename,int size ){
  key_t key;

  // Request a unique key for the shared memory block using ftok
  // Each proj_id creates a unique key for the same filename, so we can create multiple shared memory blocks with the same filename but different proj_id values.
  key = ftok(filename, 0);
  if (key == IPC_RESULT_ERROR) {
    return IPC_RESULT_ERROR;
  }

  // create or get the shared memory block using shmget
  return shmget(key, size, IPC_CREAT | 0664);
}

char* attach_memory_block(const char* filename, int size){
  int shared_block_id = get_shared_block(filename, size);

  if (shared_block_id == IPC_RESULT_ERROR) {
    return NULL;
  }

  // attach the shared memory block using shmat
  return (char*)shmat(shared_block_id, NULL, 0);
}

bool detach_memory_block(char* block){
  return (shmdt(block) != IPC_RESULT_ERROR);
}

bool delete_memory_block(const char* filename){
  int shared_block_id = get_shared_block(filename, BLOCK_SIZE);

  if (shared_block_id == IPC_RESULT_ERROR) {
    return false;
  }

  // delete the shared memory block using shmctl
  return (shmctl(shared_block_id, IPC_RMID, NULL) != IPC_RESULT_ERROR);
}