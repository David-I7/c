#include <stdio.h>
#include<unistd.h>
#include <sys/mman.h>

#define PAGE_SIZE 4096 

void sbrkExample(){
  void* initialProgramBreak = sbrk(0);
  void* oldProgramBreak = sbrk(PAGE_SIZE / 2); // Increase the program break by 2048 bytes
  void* newProgramBreak = sbrk(0); // Increase the program break by another 2048 bytes
  printf("Current program break: %p\n", initialProgramBreak);
  printf("First new program break: %p\n", oldProgramBreak);
  printf("Second new program break: %p\n", newProgramBreak);
  printf("Difference between new and old program break: %ld bytes\n", (char*)newProgramBreak - (char*)oldProgramBreak);

  sbrk(-PAGE_SIZE / 2); // Decrease the program break by 2048 bytes
  void* finalProgramBreak = sbrk(0);
  printf("Final program break: %p\n", finalProgramBreak);
}

void mmapExample(){
  void* first = mmap(NULL, PAGE_SIZE / 2, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  void* endAddr = ((char*)first + 2048);
  *((int*)endAddr) = 1; // Won't produce seg fault because mmap rounds up to the nearest page size
  printf("First mapped address: %p\n", first);
  printf("End address of first mapping: %p\n", endAddr);
  munmap(first, PAGE_SIZE / 2);

  void* second = mmap(NULL, PAGE_SIZE , PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
  endAddr = ((char*)second + PAGE_SIZE);
  *((int*)endAddr) = 1; // Potentially produces seg fault
  printf("Second mapped address: %p\n", second);
  printf("End address of second mapping: %p\n", endAddr);
}

int main(){  
  sbrkExample();
  mmapExample();
  return 0;
}