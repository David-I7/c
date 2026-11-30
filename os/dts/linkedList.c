#include "./linkedList.h"
#include "math.h"
#include <stdint.h>
#include <stdlib.h>
#include <stdio.h>


LinkedList* const linkedListCreate(){
  LinkedList* list =  malloc(sizeof(LinkedList)); 
  if (list == NULL) return NULL;
  list->size = 0;
  list->head = NULL;
  list->tail = NULL;

  return list;
}

LinkedList* const linkedListCreateFromRange(int start, int end, int step){
  LinkedList* const list = linkedListCreate();
  if (list == NULL){
    return list;
  }

  if ((step > 0 && start >= end) || (step < 0 && start <= end) || (step == 0)) return list;

  double rawCount = ((double)end - (double)start) / (double)step;                
  if (rawCount <= 0) return list;                                                
  size_t count = (size_t)ceil(rawCount);

  for(size_t i = 0; i < count; ++i){
    int* item = malloc(sizeof(int));
    if (item == NULL) {
      linkedListFree(list);
      return NULL;
    }
    *item = (int)((int64_t)start + (int64_t)i * step);
    LinkedList* res = linkedListPushBack(list, item);
    if (res == NULL) {
      free(item);
      linkedListFree(list);
      return NULL;
    }
  }

  return list;
}

LinkedList* const linkedListCreateFromList(void** items, size_t count){
  LinkedList* const list = linkedListCreate();
  if (list == NULL){
    return list;
  }

  if (items == NULL || count == 0) return list;

  for(size_t i = 0; i < count; ++i){
    void* item = items[i];
    LinkedList* res = linkedListPushBack(list, item);
    if (res == NULL) {
      free(item);
      linkedListFree(list);
      return NULL;
    }
  }

  return list;
}

static LinkedListNode* linkedListNodeCreate(void* data){
  LinkedListNode* node = malloc(sizeof(LinkedListNode));
  if (node == NULL) return NULL;
  node->data = data;
  node->next = NULL;
  return node;
}

LinkedList* linkedListPushBack(LinkedList* list,void* data){
  if (list == NULL) return NULL;

  LinkedListNode* node = linkedListNodeCreate(data);
  if (node == NULL) return NULL;

  if (list->size == 0){
    list->head = node;
    list->tail = list->head;
    list->size = 1;
    return list;
  }

  list->tail->next = node;
  list->tail = node;
  list->size++;

  return list;
}

LinkedList* linkedListPushFront(LinkedList* list,void* data){
  if (list == NULL) return NULL;

  LinkedListNode* node = linkedListNodeCreate(data);
  if (node == NULL) return NULL;

  if (list->size == 0){
    list->head = node;
    list->tail = list->head;
    list->size = 1;
    return list;
  }

  node->next = list->head;
  list->head = node;
  list->size++;

  return list;
}

void linkedListFree(LinkedList* list){
  linkedListFreeWith(list, free);
}

void linkedListFreeWith(LinkedList* list,void (*freeData)(void*)){
  if (list == NULL) return;
  
  LinkedListNode* cur = list->head;
  LinkedListNode* tmp;
  while(cur != NULL){
    if (freeData != NULL){
      freeData(cur->data);
    }
    tmp = cur;
    cur = cur->next;
    free(tmp);
  }

  free(list);
}

void linkedListPrint(LinkedList* list,void (*printData)(void*)){
  if (list == NULL) return;

  LinkedListNode* cur = list->head;
  while(cur != NULL){
    printData(cur->data);
    cur = cur->next;
  }
}