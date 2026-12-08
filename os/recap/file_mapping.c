#include <stdio.h>
#include <time.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/mman.h>

void measure_standard_c_io_perf(){
  struct timespec start, end;
  char buff[4096];

  FILE* file = fopen("data/lorem_ipsum_big.txt", "r");

  if (file == NULL) {
    perror("Error opening file");
    return;
  }
  
  clock_gettime(CLOCK_MONOTONIC, &start);
  int readCount = 0;
  while((readCount = fread(buff,sizeof(char), 4096, file)) > 0){
    for (int i = 0; i < readCount; i++) {
      char c = buff[i]; // Access each byte to simulate reading
    }
  }
  clock_gettime(CLOCK_MONOTONIC, &end);
  
  double elapsed = (end.tv_sec - start.tv_sec) * 1000.0
               + (end.tv_nsec - start.tv_nsec) / 1e6;
  printf("Time taken to read file: %f milliseconds\n", elapsed);
  fclose(file);
}

void measure_non_standard_c_io_perf(){
  struct timespec start, end;
  char buff[4096];

  int fd = open("data/lorem_ipsum_big.txt", O_RDONLY);

  if (fd == -1) {
    perror("Error opening file");
    return;
  }
  
  clock_gettime(CLOCK_MONOTONIC, &start);
  int readCount = 0;
  while((readCount = read(fd, buff, 4096)) > 0){
    for (off_t i = 0; i < readCount; i++) {
      char c = buff[i]; // Access each byte to simulate reading
    }
  }
  clock_gettime(CLOCK_MONOTONIC, &end);
  
  double elapsed = (end.tv_sec - start.tv_sec) * 1000.0
               + (end.tv_nsec - start.tv_nsec) / 1e6;
  printf("Time taken to read file: %f milliseconds\n", elapsed);
  close(fd);
}

void measure_mmap_io_perf(){
  struct timespec start, end;
  int fd = open("data/lorem_ipsum_big.txt", O_RDONLY);

  if (fd == -1) {
    perror("Error opening file");
    return;
  }

  
  
  // Get the size of the file
  off_t file_size = lseek(fd, 0, SEEK_END);
  lseek(fd, 0, SEEK_SET); // Reset file offset to the beginning

  // Memory-map the file
  char *mapped = mmap(NULL, file_size, PROT_READ, MAP_PRIVATE, fd, 0);
  if (mapped == MAP_FAILED) {
    perror("Error mapping file");
    close(fd);
    return;
  }

  clock_gettime(CLOCK_MONOTONIC, &start);
  // Simulate reading the entire mapped region
  for (off_t i = 0; i < file_size; i++) {
    char c = mapped[i]; // Access each byte to simulate reading
  }

  clock_gettime(CLOCK_MONOTONIC, &end);

  double elapsed = (end.tv_sec - start.tv_sec) * 1000.0
               + (end.tv_nsec - start.tv_nsec) / 1e6;
  printf("Time taken to read file using mmap: %f milliseconds\n", elapsed);

  // Clean up
  munmap(mapped, file_size);
  close(fd);
}

int main(){
  //measure_non_standard_c_io_perf(); <- Slowest
  //measure_standard_c_io_perf(); <- Mid
  //measure_mmap_io_perf(); <- Fastest
}