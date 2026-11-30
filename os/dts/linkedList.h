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
LinkedList* const linkedListCreateFromList(void** items, size_t count);
LinkedList* linkedListPushBack(LinkedList*,void* data);
LinkedList* linkedListPushFront(LinkedList*,void* data);
void linkedListFreeWith(LinkedList*,void (*freeData)(void*));
void linkedListFree(LinkedList*);
void linkedListPrint(LinkedList*,void (*printData)(void*));