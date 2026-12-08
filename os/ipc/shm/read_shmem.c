#include <stdio.h>
#include <stdlib.h>
#include "shared_memory.h"

int main(int argc, char* argv[]){
  if(argc != 1){
    fprintf(stderr, "Usage: %s\n", argv[0]);
    return -1;
  }
  
  char* block = attach_memory_block(FILENAME, BLOCK_SIZE);

  if(block == NULL){
    fprintf(stderr, "Error: Could not attach to shared memory block\n");
    return -1;
  }

  printf("Reading from shared memory: %s\n", block);

  detach_memory_block(block);
  
  return 0;

}