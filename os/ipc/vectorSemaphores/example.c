#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/shm.h>
#include<sys/sem.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<signal.h>
#include<stdlib.h>
#include<stdio.h>

#define N 10
pid_t p;
int shmid, semid; int *buf;
void finalizare(int);
void g(int sig){
  if(p==getpid()){
    wait(NULL); finalizare(0);
  } 
  else exit(0);
}

void initializare(){
  if((shmid=shmget(IPC_PRIVATE,N*sizeof(int),S_IRWXU))==-1){
    perror("shmget"); finalizare(1);
  }
  if((semid=semget(IPC_PRIVATE,3,S_IRWXU))==-1){
    perror("semget"); finalizare(2);
  }
  if((buf=(int*)shmat(shmid,NULL,0))==(int *)-1){
    perror("shmat"); finalizare(3);
  }
  signal(SIGINT,g);
}
void finalizare(int n){
  switch(n){
    default:shmdt(buf);
    case 3: semctl(semid,0,IPC_RMID);
    case 2: shmctl(shmid,IPC_RMID,NULL);
    case 1: ;
  }
  exit(n);
}

int main(){
  int b,v; struct sembuf sop;
  initializare();
  p=getpid(); sop.sem_flg=0; 
  /* sem_num: 0=mutex, 1=empty, 2=full */
  sop.sem_num=0; sop.sem_op=1; semop(semid,&sop,1); /* mutex:=1 */
  sop.sem_num=1; sop.sem_op=N; semop(semid,&sop,1); /* empty:=N */
  b=v=0; /* buf[0] ... buf[N-1]: buffer */
  if(fork()){ /* parinte = producator */
    int item; item=0;
    while(1){
      ++item; /* item=produce_item() */
      sop.sem_num=1; sop.sem_op=-1; semop(semid,&sop,1); /* down(&empty) */
      sop.sem_num=0; sop.sem_op=-1; semop(semid,&sop,1); /* down(&mutex) */
      buf[b]=item; b=(b+1)%N; /* insert_item(item) */
      sop.sem_num=0; sop.sem_op=1; semop(semid,&sop,1); /* up(&mutex) */
      sop.sem_num=2; sop.sem_op=1; semop(semid,&sop,1); /* up(&full) */
    }
  }
  else{ /* copil = consumator */
    int item;
    while(1){
      sop.sem_num=2; sop.sem_op=-1; semop(semid,&sop,1); /* down(&full) */
      sop.sem_num=0; sop.sem_op=-1; semop(semid,&sop,1); /* down(&mutex) */
      item=buf[v]; v=(v+1)%N; /* item=remove_item() */
      sop.sem_num=0; sop.sem_op=1; semop(semid,&sop,1); /* up(&mutex) */
      sop.sem_num=1; sop.sem_op=1; semop(semid,&sop,1); /* up(&empty) */
      printf("%d\n",item); /* consume_item(item) */
    }
  }
  finalizare(0);
  return 0;
}