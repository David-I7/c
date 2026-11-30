#include "./unorderedMap.h"
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static size_t DEFAULT_CAPACITY = 10;
static size_t MAX_CAPACITY = SIZE_MAX / sizeof(Entry*);

size_t hashStr(const void* key) {                   
  const unsigned char* s = key;                     
  size_t h = 5381;                                  
  int c;                                            
  while ((c = *s++)) h = ((h << 5) + h) + (size_t)c;
  return h;                                         
}                                                   
                                                    
int equalsStr(const void* a, const void* b) {       
  return strcmp((const char*)a, (const char*)b) == 0;                                                
}                                                   
                                                                      
size_t hashInt(const void* key) {                   
  uint32_t x = (uint32_t)(*(const int*)key);        
  x = ((x >> 16) ^ x) * 0x45d9f3bu;                 
  x = ((x >> 16) ^ x) * 0x45d9f3bu;                 
  x = (x >> 16) ^ x;                                
  return (size_t)x;                                 
}                                                   
                                                    
int equalsInt(const void* a, const void* b) {       
  return *(const int*)a == *(const int*)b;          
}

static Entry* createEntry(void* key,void* value,Entry* next){
  Entry* entry = malloc(sizeof(Entry));
  if(entry == NULL) return NULL;
  entry->next = next;
  entry->key = key;
  entry->value = value;

  return entry;
}

static int freeEntryWith(Entry* entry,void(*freeKey)(void*),void(*freeValue)(void*)){
  if (entry == NULL) return 0;
  
  Entry* next;
  while(entry != NULL){
    if (freeKey != NULL) {
      freeKey(entry->key);
    }
    if (freeValue != NULL) {
      freeValue(entry->value);
    }
    next = entry->next;
    free(entry);
    entry = next;
  }

  return 1;
}

static size_t hash(UnorderedMap* map,const void* key){
  return map->hashFn(key) % map->capacity;
}

static int reallocMap(UnorderedMap* map, size_t newCapacity){
  if (map == NULL) return 0;

  if (newCapacity < DEFAULT_CAPACITY){
    newCapacity = DEFAULT_CAPACITY;
  }

  if (newCapacity == map->capacity) return 1;

  Entry** newBuckets = calloc(newCapacity,sizeof(Entry*));
  if (newBuckets == NULL){
    return 0;
  }

  for (size_t i = 0; i < map->capacity; i++){
    Entry* entry = map->buckets[i];
    while(entry != NULL){
      size_t h = map->hashFn(entry->key) % newCapacity;
      Entry* next = entry->next;
      entry->next = newBuckets[h];
      newBuckets[h] = entry;
      entry = next;
    }
  }

  free(map->buckets);
  map->buckets = newBuckets;
  map->capacity = newCapacity;

  return 1;
}

static int checkShouldGrow(UnorderedMap* map){
  if (map == NULL) return 0;
  size_t newCapacity = map->capacity <= MAX_CAPACITY / 2 ? map->capacity * 2 : MAX_CAPACITY;
  int shouldGrow = newCapacity != map->capacity && map->size > newCapacity;
  if (shouldGrow){
    if(reallocMap(map, newCapacity) == 0){
      return 0;
    }
  }
  return 1;
}

static int checkShouldShrink(UnorderedMap* map){
  if (map == NULL) return 0;
  size_t newCapacity = map->capacity / 2 < DEFAULT_CAPACITY ? DEFAULT_CAPACITY : map->capacity / 2;
  int shouldShrink = newCapacity != map->capacity && map->size < newCapacity;
  if (shouldShrink){
    if (reallocMap(map, newCapacity) == 0){
      return 0;
    }
  }
  return 1;
}

UnorderedMap* unorderedMapCreate(EqualsFn equalsFn, HashFn hashFn){
  if (equalsFn == NULL || hashFn == NULL) return NULL;
  UnorderedMap* map = malloc(sizeof(UnorderedMap));
  if (map == NULL) return NULL;

  map->buckets = calloc(DEFAULT_CAPACITY, sizeof(Entry*));
  if (map->buckets == NULL){
    free(map);
    return NULL;
  }

  map->capacity = DEFAULT_CAPACITY;
  map->size = 0;
  map->hashFn = hashFn;
  map->equalsFn = equalsFn;
  
  return map;
}

int unorderedMapContains(UnorderedMap* map,const void* key){
  if (map == NULL || map->size == 0) return 0;
  size_t h = hash(map, key);

  Entry* entry = map->buckets[h];
  while(entry != NULL){
    if (map->equalsFn(entry->key,key)) return 1;
    entry = entry->next;
  }

  return 0;
}

int unorderedMapInsert(UnorderedMap* map,void* key, void* value){
  return unorderedMapInsertFreeWith(map, key, value, free);
}

int unorderedMapInsertFreeWith(UnorderedMap* map,void* key, void* value,void(*freeValue)(void*)){
  if (map == NULL) return 0;
  size_t h = hash(map, key);

  Entry* entry = map->buckets[h];
  while(entry != NULL){
    if (map->equalsFn(entry->key,key)){
      if (freeValue != NULL && entry->value != value) {
        freeValue(entry->value);
      }
      entry->value = value;
      return 1;
    };
    entry = entry->next;
  }

  entry = createEntry(key, value, map->buckets[h]);
  if (entry == NULL) return 0;
  map->buckets[h] = entry;
  map->size++;

  checkShouldGrow(map);

  return 1;
}

int unorderedMapDelete(UnorderedMap* map,void* key){
  return unorderedMapDeleteFreeWith(map, key, free,free);
}

int unorderedMapDeleteFreeWith(UnorderedMap* map,void* key,void(*freeKey)(void*),void(*freeValue)(void*)){
  if (map == NULL || map->size == 0) return 0;
  size_t h = hash(map, key);

  Entry* entry = map->buckets[h];
  Entry* prev = NULL;
  while(entry != NULL){
    if (map->equalsFn(entry->key,key)){
      if (prev != NULL){
        prev->next = entry->next;
      }else{
        map->buckets[h] = entry->next;
      }
      if (freeKey != NULL){
        freeKey(entry->key);
      }
      if (freeValue != NULL) {
        freeValue(entry->value);
      }

      free(entry);
      map->size--;

      checkShouldShrink(map);

      return 1;
    };
    prev=entry;
    entry = entry->next;
  }
  return 0;
}

void* unorderedMapGet(UnorderedMap* map,void* key){
  if (map == NULL || map->size == 0) return NULL;
  size_t h = hash(map,key);

  Entry* entry = map->buckets[h];
  while(entry != NULL){
    if (map->equalsFn(entry->key,key)){
      return entry->value;
    }
    entry = entry->next;
  }

  return NULL;
}

void unorderedMapFree(UnorderedMap* map){
  unorderedMapFreeWith(map, free,free); 
}

void unorderedMapFreeWith(UnorderedMap* map,void(*freeKey)(void*),void(*freeValue)(void*)){
  if (map == NULL) return;
  for(size_t i = 0; i < map->capacity; i++){
    Entry* entry = map->buckets[i];
    freeEntryWith(entry,freeKey,freeValue);
  }
  free(map->buckets);
  free(map);
}

void unorderedMapPrint(UnorderedMap* map,void(*printKey)(void*),void(*printValue)(void*)){
  if (map == NULL || printKey == NULL || printValue == NULL) return;
  if (map->size == 0) {
    printf("{}");
    return;
  }
  printf("{\n");
  for (size_t  i = 0; i < map->capacity; i++){
    Entry* entry = map->buckets[i];
    while(entry != NULL){
      printf("  ");
      printKey(entry->key);
      printf(": ");
      printValue(entry->value);
      printf(",\n");
      entry = entry->next;
    }
  }
  printf("}");
}