#include <pthread.h>
#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 9

void* randomwait(void* arg) {
  int thread_num = *((int*)arg);
  pthread_setcanceltype(PTHREAD_CANCEL_ASYNCHRONOUS, NULL);
  
  while(1){
    int delay = rand() % 5 + 1;  
    sleep(delay);
    printf("Thread %d\n", thread_num);
  }

  return NULL;
}

int main(){
  srand(time(NULL));

  int threadIds[NUM_THREADS] = {0};
  for(int i = 0; i < NUM_THREADS; i++){
    threadIds[i] = i + 1;
  }

  int actual_thread_count = 0;
  pthread_t threads[NUM_THREADS];
  while(actual_thread_count < NUM_THREADS){
    if(pthread_create(&threads[actual_thread_count], NULL, (void*)randomwait, (void*)(&threadIds[actual_thread_count])) != 0){
      fprintf(stderr,"eroare: pthread_create");
      continue;
    }
    actual_thread_count++;
  }

  while(1){
    int thread_to_kill;
    scanf("%d",&thread_to_kill);
    if(thread_to_kill < 1 || thread_to_kill > NUM_THREADS){
      fprintf(stderr, "Numar de thread invalid. Introduceti un numar intre 1 si %d.\n", NUM_THREADS);
      continue;
    }
    if(threadIds[thread_to_kill - 1] == -1){
      fprintf(stderr, "Thread-ul %d a fost deja oprit.\n", thread_to_kill);
      continue;
    }
    threadIds[thread_to_kill - 1] = -1;
    pthread_cancel(threads[thread_to_kill - 1]);
    printf("Thread-ul %d a fost oprit.\n", thread_to_kill);
    actual_thread_count--;
    if(actual_thread_count == 0){
      printf("Toate thread-urile au fost oprite. Programul se va inchide.\n");
      break;
    }
  }

  return 0;
}