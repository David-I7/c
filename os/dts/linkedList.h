#pragma once

#include <math.h>
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>


#ifndef FREE_FN
#define FREE_FN
typedef void (*FreeFn)(void* ptr);
#endif

typedef struct LinkedListNode {
  void* data;
  struct LinkedListNode* next;
} LinkedListNode;

typedef struct LinkedList{
  FreeFn freeFn;
  LinkedListNode* head;
  LinkedListNode* tail;
  size_t size;
} LinkedList;

LinkedList* const linkedListCreate(FreeFn freeFn);
LinkedList* const linkedListCreateFromRange(int start, int end, int step);
LinkedList* const linkedListCreateFromList(FreeFn freeFn,void** items, size_t count);
LinkedList* linkedListPushBack(LinkedList*,void* data);
LinkedList* linkedListPushFront(LinkedList*,void* data);
void linkedListFree(LinkedList*);
void linkedListPrint(LinkedList*,void (*printData)(void*));