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
  linkedListPrint(list, printInt);
  linkedListFree(list);

  printf("\n");

  LinkedList* list2 = linkedListCreate();
  int one = 1;
  int two = 2;
  int three = 3;
  linkedListPushBack(list2, &one);
  linkedListPushBack(list2, &two);
  linkedListPushFront(list2, &three);
  linkedListPrint(list2, printInt);
  linkedListFreeWith(list2, NULL);

  printf("\n");
  printf("\n");

  Vector* vector = vectorCreateFromRange(0, 10, 1);
  vectorPrint(vector, printInt);
  vectorFree(vector);

  Vector* vector2 = vectorCreateWithCapacity(3);
  vectorPushBack(vector2, &one);
  vectorPushBack(vector2, &two);
  vectorPushFront(vector2, &three);
  vectorPrint(vector2, printInt);
  vectorFreeWith(vector2, NULL);
}