#include<sys/types.h>
#include<sys/ipc.h>
#include<sys/msg.h>
#include<unistd.h>
#include<sys/stat.h>
#include<sys/wait.h>
#include<fcntl.h>
#include<stdlib.h>
#include<stdio.h>

pid_t p;
int msqid;
void finalizare(int);
void initializare(){
  if((msqid=msgget(IPC_PRIVATE,S_IRWXU))==-1){
    perror("msgget"); finalizare(1);
  }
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

void genprod(char *nume, long tip, int increment, int nr){
  if(!fork()){
    int item,i; struct mesaj m;
    m.tip=tip; item=0;
    i=0; 
    do{
      item+=increment; /* item=produce_item() */
      m.valoare=item; /* build_message(&m,item) */
      msgsnd(msqid,&m,sizeof(int),0); /* send(consumer,&m) */
      ++i;
    }while(i<nr);
    printf("Producator %s de tip %ld: trimise %d\n",nume,tip,i);
    exit(0);
  }
}

void gencons(char *nume, long tip, int nr){
  if(!fork()){
    int item,i; struct mesaj m;
    i=0; 
    do{
      msgrcv(msqid,&m,sizeof(int),tip,0); /* receive(producer,&m) */
      item=m.valoare; /* item=extract_item(&m) */
      printf("%d\n",item); /* consume_item(item) */
      ++i;
    }while(i<nr);
    printf("Consumator %s de tip %ld: primite %d\n",nume,tip,i);
    exit(0);
  }
}

int main(){
  initializare(); p=getpid();
  genprod("A",1,1,2); genprod("B",1,10,3); genprod("C",2,100,5);
  gencons("x",1,5); gencons("y",2,1); gencons("z",2,4);
  while(wait(NULL)!=-1);
  finalizare(0);
  return 0;
}