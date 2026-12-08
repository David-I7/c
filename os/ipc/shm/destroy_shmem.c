#include "shared_memory.h"
#include <stdio.h>

int main(int argc, char* argv[]){
  if(argc != 1){
    fprintf(stderr, "Usage: %s\n", argv[0]);
    return -1;
  }
  
  if(!delete_memory_block(FILENAME)){
    fprintf(stderr, "Error: Could not delete shared memory block\n");
    return -1;
  }

  printf("Shared memory block deleted successfully\n");
  
  return 0;

}