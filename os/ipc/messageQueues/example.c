#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<signal.h>
#include<stdlib.h>
#include<stdio.h>

pid_t p;
int msqid;
void finalizare(int);
void g(int sig){
  if(p==getpid()){
    wait(NULL); finalizare(0);
  } 
  else exit(0);
}
void initializare(){
  if((msqid=msgget(IPC_PRIVATE,S_IRWXU))==-1){
    perror("msgget"); finalizare(1);
  }
  signal(SIGINT,g);
}
void finalizare(int n){
  switch(n){
    default:
    msgctl(msqid,IPC_RMID,NULL);
    case 1: ;
  }
  exit(n);
}
struct mesaj{long tip; int valoare;};

int main(){
  initializare(); p=getpid();
  if(fork()){ /* parinte = producator */
    int item; struct mesaj m;
    m.tip=1l; item=0;
    while(1){
      ++item; /* item=produce_item() */
      m.valoare=item; /* build_message(&m,item) */
      msgsnd(msqid,&m,sizeof(int),0); /* send(consumer,&m) */
    }
  }else{ /* copil = consumator */
      int item; struct mesaj m;
      while(1){
        msgrcv(msqid,&m,sizeof(int),1l,0); /* receive(producer,&m) */
        item=m.valoare; /* item=extract_item(&m) */
        printf("%d\n",item); /* consume_item(item) */
      }
  }
  finalizare(0);
  return 0;
}