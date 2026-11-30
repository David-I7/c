#include "dts/linkedList.h"
#include "dts/unorderedMap.h"
#include "dts/vector.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void printInt(void* data){
  printf("%d", *(int*)data);
}

void printStr(void* data){
  printf("\"%s\"", (char*)data);
}

static char* allocStr(const char* s){
  char* copy = malloc(strlen(s) + 1);
  if (copy != NULL) strcpy(copy, s);
  return copy;
}

static int* allocInt(int v){
  int* p = malloc(sizeof(int));
  if (p != NULL) *p = v;
  return p;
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

  printf("\n");

  UnorderedMap* map = unorderedMapCreate(equalsStr, hashStr);
  unorderedMapInsert(map, allocStr("one"), allocInt(1));
  unorderedMapInsert(map, allocStr("two"), allocInt(2));
  unorderedMapInsert(map, allocStr("three"), allocInt(3));
  unorderedMapInsert(map, "two", allocInt(22)); 
  unorderedMapDelete(map, "one");
  unorderedMapPrint(map, printStr, printInt);
  printf("\n");
  unorderedMapFree(map);
  printf("\n");

  UnorderedMap* map2 = unorderedMapCreate(equalsInt, hashInt);
  char valOne[] = "one";
  char valTwo[] = "two";
  char valThree[] = "three";
  unorderedMapInsertFreeWith(map2, &one, valOne, NULL);
  unorderedMapInsertFreeWith(map2, &two, valTwo, NULL);
  unorderedMapInsertFreeWith(map2, &three, valThree, NULL);
  unorderedMapDeleteFreeWith(map2, &two, NULL, NULL);
  unorderedMapPrint(map2, printInt, printStr);
  printf("\n");
  unorderedMapFreeWith(map2, NULL, NULL);
}