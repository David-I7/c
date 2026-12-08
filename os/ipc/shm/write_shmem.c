#include "shared_memory.h"

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char* argv[]){
  if(argc != 2){
    fprintf(stderr, "Usage: %s <stuff-to-write>\n", argv[0]);
    return -1;
  }
  
  char* block = attach_memory_block(FILENAME, BLOCK_SIZE);

  if(block == NULL){
    fprintf(stderr, "Error: Could not attach to shared memory block\n");
    return -1;
  }

  printf("Writing to shared memory: %s\n", argv[1]);
  snprintf(block, BLOCK_SIZE, "%s", argv[1]);

  detach_memory_block(block);
  
  return 0;

}