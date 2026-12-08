#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#ifndef FREE_FN
#define FREE_FN
typedef void (*FreeFn)(void* ptr);
#endif

#ifndef EQUALS_FN
#define EQUALS_FN
typedef int (*EqualsFn)(const void* a, const void* b);
#endif

#ifndef HASH_FN
#define HASH_FN
typedef size_t (*HashFn)(const void* key);
#endif

typedef struct Entry{
  void* key;
  void* value;
  struct Entry* next;
} Entry;

typedef struct UnorderedMap{
  EqualsFn equalsFn;
  HashFn hashFn;
  FreeFn freeKey;
  FreeFn freeValue;
  Entry** buckets;
  size_t capacity;
  size_t size;
} UnorderedMap;

// Utilities for common types
size_t hashStr(const void* key);                                                                                                    
int equalsStr(const void* a, const void* b);                                                                                                                                        
size_t hashInt(const void* key);                                                                                                   
int equalsInt(const void* a, const void* b);

UnorderedMap* unorderedMapCreate(EqualsFn, HashFn, FreeFn freeKey, FreeFn freeValue);
int unorderedMapContains(UnorderedMap*,const void*);
int unorderedMapInsert(UnorderedMap*,void* key, void* value);
int unorderedMapDelete(UnorderedMap*,void* key);
void* unorderedMapGet(UnorderedMap*,void* key);
void unorderedMapFree(UnorderedMap*);
void unorderedMapPrint(UnorderedMap*,void(*printKey)(void*),void(*printValue)(void*));