#pragma once
#include "stdlib.h"

typedef struct Vector{
  void** items;
  size_t capacity;
  size_t size;
} Vector;

Vector* const vectorCreate();
Vector* const vectorCreateWithCapacity(size_t defaultCapacity);
Vector* const vectorCreateFromRange(int start, int end, int step);
int vectorPushBack(Vector*,void* data);
int vectorPushFront(Vector*,void* data);
int vectorRemoveFront(Vector*);
int vectorRemoveBack(Vector*);
int vectorRemoveFrontFreeWith(Vector*,void (*freeData)(void*));
int vectorRemoveBackFreeWith(Vector*,void (*freeData)(void*));
int vectorInsertAt(Vector*,size_t index,void* data);
int vectorRemoveAt(Vector*,size_t index);
int vectorRemoveAtFreeWith(Vector*,size_t index,void (*freeData)(void*));
void* vectorGetAt(Vector*,size_t index);
int vectorSetAt(Vector*,size_t index,void* data);
int vectorSetAtFreeWith(Vector*,size_t index,void* data,void (*freeData)(void*));
void vectorFreeWith(Vector*,void (*freeData)(void*));
void vectorFree(Vector*);
void vectorPrint(Vector*,void (*printData)(void*));