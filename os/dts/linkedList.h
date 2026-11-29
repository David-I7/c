#pragma once
#include "stdlib.h"

typedef struct LinkedListNode {
  void* data;
  struct LinkedListNode* next;
} LinkedListNode;

typedef struct LinkedList{
  LinkedListNode* head;
  LinkedListNode* tail;
  size_t size;
} LinkedList;

LinkedList* const linkedListCreate();
LinkedList* const linkedListCreateFromRange(int start, int end, int step);
LinkedList* linkedListPushback(LinkedList*,void* data);
LinkedList* linkedListPushfront(LinkedList*,void* data);
void linkedListFreeWith(LinkedList*,void (*freeData)(void*));
void linkedListFree(LinkedList*);
void printLinkedList(LinkedList*,void (*printData)(void*));