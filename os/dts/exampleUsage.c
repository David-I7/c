#include "./linkedList.h"
#include "./unorderedMap.h"
#include "./vector.h"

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

  LinkedList* list2 = linkedListCreate(NULL);
  int one = 1;
  int two = 2;
  int three = 3;
  linkedListPushBack(list2, &one);
  linkedListPushBack(list2, &two);
  linkedListPushFront(list2, &three);
  linkedListPrint(list2, printInt);
  linkedListFree(list2);

  printf("\n");
  printf("\n");

  Vector* vector = vectorCreateFromRange(0, 10, 1);
  vectorPrint(vector, printInt);
  vectorFree(vector);

  Vector* vector2 = vectorCreateWithCapacity(NULL,3);
  vectorPushBack(vector2, &one);
  vectorPushBack(vector2, &two);
  vectorPushFront(vector2, &three);
  vectorPrint(vector2, printInt);
  vectorFree(vector2);

  printf("\n");

  UnorderedMap* map = unorderedMapCreate(equalsStr, hashStr, free, free);
  unorderedMapInsert(map, allocStr("one"), allocInt(1));
  unorderedMapInsert(map, allocStr("two"), allocInt(2));
  unorderedMapInsert(map, allocStr("three"), allocInt(3));
  unorderedMapInsert(map, "two", allocInt(22)); 
  unorderedMapDelete(map, "one");
  unorderedMapPrint(map, printStr, printInt);
  printf("\n");
  unorderedMapFree(map);
  printf("\n");

  UnorderedMap* map2 = unorderedMapCreate(equalsInt, hashInt, NULL, NULL);
  char valOne[] = "one";
  char valTwo[] = "two";
  char valThree[] = "three";
  unorderedMapInsert(map2, &one, valOne);
  unorderedMapInsert(map2, &two, valTwo);
  unorderedMapInsert(map2, &three, valThree);
  unorderedMapDelete(map2, &two);
  unorderedMapPrint(map2, printInt, printStr);
  printf("\n");
  unorderedMapFree(map2);
}