#include "dts/linkedList.h"
#include "dts/vector.h"
#include <stdio.h>
#include <string.h>

typedef char* string;

void printInt(void* data){
  printf("%d ", *(int*)data);
}

int main(){

  LinkedList* list = linkedListCreateFromRange(0, 10, 1);
  printLinkedList(list, printInt);
  linkedListFree(list);

  printf("\n");

  LinkedList* list2 = linkedListCreate();
  int one = 1;
  int two = 2;
  int three = 3;
  linkedListPushback(list2, &one);
  linkedListPushback(list2, &two);
  linkedListPushfront(list2, &three);
  printLinkedList(list2, printInt);
  linkedListFreeWith(list2, NULL);

  printf("\n");
  printf("\n");

  Vector* vector = vectorCreateFromRange(0, 10, 1);
  printVector(vector, printInt);
  vectorFree(vector);

  Vector* vector2 = vectorCreateWithCapacity(3);
  vectorPushback(vector2, &one);
  vectorPushback(vector2, &two);
  vectorPushfront(vector2, &three);
  printVector(vector2, printInt);
  vectorFreeWith(vector2, NULL);
}