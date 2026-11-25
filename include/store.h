#ifndef STORE_H
#define STORE_H

#include "hashtable.h"

typedef struct Store
{
    HashTable *table;
} Store;

Store *store_create(int capacity);

void store_set(Store *store, char *key, char *value);

char *store_get(Store *store, char *key);

void store_destroy(Store *store);

#endif