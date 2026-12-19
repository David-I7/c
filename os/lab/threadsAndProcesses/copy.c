#include <string.h>
#include <sys/mman.h>
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <pthread.h>

typedef struct ThreadArgs{
  int fd;
  char* dest;
  size_t size;
} ThreadArgs;

void* copy_file(void* arg){
  ThreadArgs* threadArg = (ThreadArgs*) arg;

  char* src = mmap(NULL, threadArg->size, PROT_READ, MAP_PRIVATE, threadArg->fd, 0); 
  if(src == MAP_FAILED){
    perror("mmap");
    close(threadArg->fd);
    return NULL;
  }
  close(threadArg->fd);

  memcpy(threadArg->dest, src, threadArg->size);

  munmap(src, threadArg->size);

  return NULL;
}

int main(int argc, char* argv[]){
  if (argc <= 2){
    fprintf(stderr, "Mod de utilizare: %s f1 [f2...] f\n", argv[0]);
    return -1;
  }

  for (int i = 1; i < argc - 1; i++){
    if (strcmp(argv[i], argv[argc-1]) == 0){
      fprintf(stderr, "Eroare: fisierul sursa %s este acelasi cu fisierul destinatie %s\n", argv[i], argv[argc-1]);
      return -1;
    }
  }

  size_t totalSize = 0;
  int maxFileCount = argc - 2;
  int fileCount = 0;
  size_t fileSizes[maxFileCount];
  int fds[maxFileCount];

  struct stat statbuf;
  for (int i = 1 ; i < argc - 1; i++){
     if ((fds[fileCount] = open(argv[i],O_RDONLY)) == -1){
        perror("open");
        continue;
     } 
     if (fstat(fds[fileCount],  &statbuf) == -1){
        perror("fstat");
        for(int i = 0; i<=fileCount; i++){
          close(fds[i]);
        }
        return -1;
     };
     if (statbuf.st_size == 0){
      close(fds[fileCount]);
      continue;
     }

     totalSize += statbuf.st_size;
     fileSizes[fileCount] = statbuf.st_size;
     fileCount+=1;
  }

  int fd = open(argv[argc-1], O_RDWR | O_CREAT | O_TRUNC, S_IRUSR | S_IWUSR | S_IRGRP | S_IROTH);

  if (fd == -1){
    perror("open");
    for(int i = 0; i<fileCount; i++){
      close(fds[i]);
    }
    return -1;
  }

  // Early return
  if (totalSize == 0){
    close(fd);
    for(int i = 0; i<fileCount; i++){
      close(fds[i]);
    }
    return 0;
  }

  if(ftruncate(fd, totalSize) == -1){
    perror("ftruncate");
    for(int i = 0; i<fileCount; i++){
      close(fds[i]);
    }
    close(fd);
    return -1;
  };

  char* mappedFile = mmap(NULL, totalSize, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
  
  if (mappedFile == MAP_FAILED){
    perror("mmap");
    close(fd);
    for(int i = 0; i<fileCount; i++){
      close(fds[i]);
    }
    return -1;
  }

  close(fd);

  ThreadArgs args[fileCount];
  pthread_t threads[fileCount];
  int threadCount = 0;
  size_t offset = 0;
  for(int i = 0; i < fileCount; i++){
    args[i].fd = fds[i];
    args[i].dest = mappedFile + offset;
    args[i].size = fileSizes[i];
    if (pthread_create(&threads[threadCount], NULL, copy_file, &args[i]) != 0){
      fprintf(stderr,"eroare: pthread_create");
      close(fds[i]);
    }else{
      offset += fileSizes[i];
      threadCount++;
    }
  }
  
  for (int i = 0; i < threadCount; i++){
    if(pthread_join(threads[i],NULL) != 0){
      fprintf(stderr,"eroare: pthread_join");
    };
  }

  munmap(mappedFile,totalSize);
  return 0;
}