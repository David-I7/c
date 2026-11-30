#include "./vector.h"
#include "stdlib.h"
#include "math.h"
#include "stdio.h"
#include "stdint.h"

static size_t DEFAULT_CAPACITY = 4;
static size_t MAX_CAPACITY = SIZE_MAX / sizeof(void*);

static size_t max(size_t a, size_t b){
  return a > b ? a : b;
}

Vector* const vectorCreate(){
  return vectorCreateWithCapacity(DEFAULT_CAPACITY);
}

Vector* const vectorCreateWithCapacity(size_t initialCapacity){
  Vector* vector = malloc(sizeof(Vector));
  if(vector == NULL) return NULL;

  //  Check for overflow when calculating the size of the allocation
  if (initialCapacity > MAX_CAPACITY){
    initialCapacity = MAX_CAPACITY;
  };

  if (initialCapacity > 0){
    vector->items = malloc(sizeof(void*) * initialCapacity);
    
    if (vector->items == NULL) {
      free(vector); 
      return NULL;
    }
  }else{
    vector->items = NULL;
    initialCapacity = 0;
  }

  vector->capacity = initialCapacity;
  vector->size = 0;
  return vector;
}

Vector* const vectorCreateFromRange(int start, int end, int step){
  if ((step > 0 && start >= end) || (step < 0 && start <= end) || (step == 0)) return vectorCreate();

  double rawCount = ((double)end - (double)start) / (double) step;
  if (rawCount <= 0) return vectorCreate();
  size_t count = (size_t)ceil(rawCount);

  Vector* v = vectorCreateWithCapacity(count);
  if (v == NULL) return NULL;

  for(size_t i = 0; i < count; i++){
    int* item = malloc(sizeof(int));
    if (item == NULL){
      vectorFree(v);
      return NULL;
    }
    *item = (int)((int64_t)start + (int64_t)i * step);
    int res = vectorPushBack(v, item);
    if (res == 0){
      free(item);
      vectorFree(v);
      return NULL;
    }
  }

  return v;
}

static Vector* reallocVector(Vector* vector, size_t newCapacity){
  if (vector == NULL) return NULL;

  if (newCapacity < vector->size || (vector->capacity == MAX_CAPACITY && newCapacity > MAX_CAPACITY)) return NULL;

  if (newCapacity > MAX_CAPACITY){
    newCapacity = MAX_CAPACITY;
  }

  if (newCapacity == 0){
    if (vector->capacity == 0) return NULL;
    vector->capacity = 0;
    vector->size = 0;
    free(vector->items);
    vector->items = NULL;
    return vector;
  }

  void** newData = realloc(vector->items, sizeof(void*) * newCapacity);
  if (newData == NULL) return NULL;
  vector->items = newData;
  vector->capacity = newCapacity;

  return vector;
}

static int checkGrowVector(Vector* vector){
  if(vector == NULL) return 0;
  int shouldGrow = vector->size == vector->capacity;
  if (shouldGrow){
    if (vector->capacity == MAX_CAPACITY) return 0;
    size_t newCapacity = 0;
    if(vector->capacity == 0){
      newCapacity = DEFAULT_CAPACITY;
    }else if (vector->capacity <= MAX_CAPACITY / 2){
      newCapacity = vector->capacity * 2;
    }else{
      newCapacity = MAX_CAPACITY;
    } 
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
  }
  return 1;
}

static int checkShrinkVector(Vector* vector){
  if(vector == NULL) return 0;
  int shouldShrink = vector->capacity > DEFAULT_CAPACITY && vector->size < vector->capacity / 3;
  if (shouldShrink){
    size_t newCapacity = max(vector->capacity / 2, DEFAULT_CAPACITY);
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
  }
  return 1;
}

int vectorPushBack(Vector* vector,void* data){
  if (vector == NULL) return 0;

  if (checkGrowVector(vector) == 0) {
    return 0;
  }

  vector->items[vector->size++] = data;
  return 1;
}

int vectorPushFront(Vector* vector,void* data){
  if (vector == NULL) return 0;

  if (checkGrowVector(vector) == 0) {
    return 0;
  }

  for(size_t i = vector->size; i > 0; i--){
    vector->items[i] = vector->items[i - 1];
  }
  vector->items[0] = data;
  vector->size++;
  return 1;
}

int vectorRemoveFront(Vector* vector){
  return vectorRemoveFrontFreeWith(vector, free);
}


int vectorRemoveBack(Vector* vector){
  return vectorRemoveBackFreeWith(vector, free);
}

int vectorRemoveFrontFreeWith(Vector* vector,void (*freeData)(void*)){
  if (vector == NULL) return 0;

  if (vector->size == 0) return 0;

  if (freeData != NULL) {
    freeData(vector->items[0]);
  }

  for(size_t i = 0; i < vector->size - 1; i++){
    vector->items[i] = vector->items[i + 1];
  }
  vector->size--;

  checkShrinkVector(vector);

  return 1;
}

int vectorRemoveBackFreeWith(Vector* vector,void (*freeData)(void*)){
  if (vector == NULL) return 0;

  if (vector->size == 0) return 0;

  if (freeData != NULL) {
    freeData(vector->items[vector->size - 1]);
  }

  vector->size--;

  checkShrinkVector(vector);

  return 1;
}

int vectorInsertAt(Vector* vector,size_t index,void* data){
  if (vector == NULL) return 0;
  if (index > vector->size) return 0;

  if (checkGrowVector(vector) == 0) {
    return 0;
  }

  for(size_t i = vector->size; i > index; i--){
    vector->items[i] = vector->items[i - 1];
  }
  vector->items[index] = data;
  vector->size++;
  return 1;
}

void* vectorGetAt(Vector* vector,size_t index){
  if (vector == NULL) return NULL;
  if (index >= vector->size) return NULL;
  return vector->items[index];
}

int vectorRemoveAtFreeWith(Vector* vector, size_t index, void (*freeData)(void*)){
  if (vector == NULL) return 0;

  if (index >= vector->size) return 0;

  if (freeData != NULL) {
    freeData(vector->items[index]);
  }

  for(size_t i = index; i < vector->size - 1; i++){
    vector->items[i] = vector->items[i + 1];
  }
  vector->size--;

  checkShrinkVector(vector);

  return 1;
}

int vectorRemoveAt(Vector* vector,size_t index){
  return vectorRemoveAtFreeWith(vector, index, free);
}

int vectorSetAtFreeWith(Vector* vector,size_t index,void* data,void (*freeData)(void*)){
  if (vector == NULL) return 0;
  if (index >= vector->size) return 0;
  void* oldData = vector->items[index];
  if (oldData == data) return 1; // No need to free if the same pointer is being set
  vector->items[index] = data;
  if (freeData != NULL) {
    freeData(oldData);
  }
  return 1;
}

int vectorSetAt(Vector* vector,size_t index,void* data){
  return vectorSetAtFreeWith(vector, index, data, free);
}

void vectorFreeWith(Vector* vector,void (*freeData)(void*)){
  if (vector == NULL) return;
  if (freeData != NULL) {
    for(size_t i = 0; i < vector->size; i++){
      freeData(vector->items[i]);
    }
  }
  free(vector->items);
  free(vector);
}

void vectorFree(Vector* vector){
  vectorFreeWith(vector, free);
}

void vectorPrint(Vector* vector,void (*printData)(void*)){
  if (vector == NULL || printData == NULL) return;

  if (vector->size == 0){
    printf("[]\n");
    return;
  }

  printf("[");
  for(size_t i = 0; i < vector->size -1; i++){
    printData(vector->items[i]);
    printf(", ");
  }
  if (vector->size > 0){
    printData(vector->items[vector->size -1]);
  }
  printf("]\n");
}