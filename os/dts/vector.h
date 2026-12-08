#pragma once

#include "stdlib.h"
#include "math.h"
#include "stdio.h"
#include "stdint.h"

#ifndef FREE_FN
#define FREE_FN
typedef void (*FreeFn)(void* ptr);
#endif

typedef struct Vector{
  void** items;
  FreeFn freeFn;
  size_t capacity;
  size_t size;
} Vector;

Vector* const vectorCreate(FreeFn freeFn);
Vector* const vectorCreateWithCapacity(FreeFn freeFn, size_t defaultCapacity);
Vector* const vectorCreateFromRange(int start, int end, int step);
int vectorPushBack(Vector*,void* data);
int vectorPushFront(Vector*,void* data);
int vectorRemoveFront(Vector*);
int vectorRemoveBack(Vector*);
int vectorInsertAt(Vector*,size_t index,void* data);
int vectorRemoveAt(Vector*,size_t index);
void* vectorGetAt(Vector*,size_t index);
int vectorSetAt(Vector*,size_t index,void* data);
void vectorFree(Vector*);
void vectorPrint(Vector*,void (*printData)(void*));