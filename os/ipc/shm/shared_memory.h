#ifndef SHARED_MEMORY_H
#define SHARED_MEMORY_H

#include <stdbool.h>

char* attach_memory_block(const char* filename, int size);
bool detach_memory_block(char* block);
bool delete_memory_block(const char* filename);

#define BLOCK_SIZE 4096
#define FILENAME "ipc/shm/shared_memory_file.txt"

#endif 