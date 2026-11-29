#include "./vector.h"
#include "stdlib.h"
#include "math.h"
#include "stdio.h"


static size_t DEFAULT_CAPACITY = 4;

Vector* const vectorCreate(){
  return vectorCreateWithCapacity(DEFAULT_CAPACITY);
}
Vector* const vectorCreateWithCapacity(size_t initialCapacity){
  Vector* vector = malloc(sizeof(Vector));
  if(vector == NULL) return NULL;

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
  if (step ==0) return vectorCreate();

  double rawCount = (end-start) / (double) step;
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
    *item = start + (int)i * step;
    int res = vectorPushback(v, item);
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

  if (newCapacity < vector->size) return NULL;

  if (newCapacity == 0){
    if (vector->capacity <= 0) return NULL;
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

static int shouldGrowVector(Vector* vector){
  if(vector == NULL) return 0;
  return vector->size == vector->capacity;
}

static int shouldShrinkVector(Vector* vector){
  if(vector == NULL) return 0;
  return vector->capacity > DEFAULT_CAPACITY && vector->size < vector->capacity / 4;
}

int vectorPushback(Vector* vector,void* data){
  if (vector == NULL) return 0;

  if (shouldGrowVector(vector)){
    size_t newCapacity = vector->capacity == 0 ? DEFAULT_CAPACITY : vector->capacity * 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
  }

  vector->items[vector->size++] = data;
  return 1;
}

int vectorPushfront(Vector* vector,void* data){
  if (vector == NULL) return 0;

  if (shouldGrowVector(vector)){
    size_t newCapacity = vector->capacity == 0 ? DEFAULT_CAPACITY : vector->capacity * 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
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

  if (shouldShrinkVector(vector)){
    size_t newCapacity = vector->capacity / 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
  }

  return 1;
}

int vectorRemoveBackFreeWith(Vector* vector,void (*freeData)(void*)){
  if (vector == NULL) return 0;

  if (vector->size == 0) return 0;

  if (freeData != NULL) {
    freeData(vector->items[vector->size - 1]);
  }

  vector->size--;

  if (shouldShrinkVector(vector)){
    size_t newCapacity = vector->capacity / 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
  }

  return 1;
}

int vectorInsertAt(Vector* vector,size_t index,void* data){
  if (vector == NULL) return 0;
  if (index > vector->size) return 0;

  if (shouldGrowVector(vector)){
    size_t newCapacity = vector->capacity == 0 ? DEFAULT_CAPACITY : vector->capacity * 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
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

  if (shouldShrinkVector(vector)){
    size_t newCapacity = vector->capacity / 2;
    Vector* result = reallocVector(vector, newCapacity);
    if (result == NULL) {
      return 0;
    }
    vector = result;
  }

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
  for(size_t i = 0; i < vector->size; i++){
    if (freeData != NULL) {
      freeData(vector->items[i]);
    }
  }
  free(vector->items);
  free(vector);
};

void vectorFree(Vector* vector){
  vectorFreeWith(vector, free);
};

void printVector(Vector* vector,void (*printData)(void*)){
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