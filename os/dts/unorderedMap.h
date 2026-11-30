#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

typedef struct Entry{
  void* key;
  void* value;
  struct Entry* next;
} Entry;

typedef int (*EqualsFn)(const void* a, const void* b);
typedef size_t (*HashFn)(const void* key);

typedef struct UnorderedMap{
  EqualsFn equalsFn;
  HashFn hashFn;
  Entry** buckets;
  size_t capacity;
  size_t size;
} UnorderedMap;

// Utilities for common types
size_t hashStr(const void* key);                                                                                                    
int equalsStr(const void* a, const void* b);                                                                                                                                        
size_t hashInt(const void* key);                                                                                                   
int equalsInt(const void* a, const void* b);

UnorderedMap* unorderedMapCreate(EqualsFn, HashFn);
int unorderedMapContains(UnorderedMap*,const void*);
int unorderedMapInsert(UnorderedMap*,void* key, void* value);
int unorderedMapInsertFreeWith(UnorderedMap*,void* key, void* value,void(*freeValue)(void*));
int unorderedMapDelete(UnorderedMap*,void* key);
int unorderedMapDeleteFreeWith(UnorderedMap*,void* key,void(*freeKey)(void*),void(*freeValue)(void*));
void* unorderedMapGet(UnorderedMap*,void* key);
void unorderedMapFree(UnorderedMap*);
void unorderedMapFreeWith(UnorderedMap*,void(*freeKey)(void*),void(*freeValue)(void*));
void unorderedMapPrint(UnorderedMap*,void(*printKey)(void*),void(*printValue)(void*));