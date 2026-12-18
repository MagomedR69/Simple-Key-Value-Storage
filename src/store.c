#include <stdlib.h>
#include "store.h"

Store *store_create(int capacity)
{

    Store *store = malloc(sizeof(Store));
    if (store == NULL)
    {
        return NULL;
    }

    store->table = malloc(sizeof(HashTable));
    if (store->table == NULL)
    {
        free(store);
        return NULL;
    }

    store->table->capacity = capacity;

    store->table->buckets = calloc(capacity, sizeof(Node *));
    if (store->table->buckets == NULL)
    {
        free(store->table);
        free(store);
        return NULL;
    }

    return store;
}

void store_set(Store *store, char *key, char *value)
{
    if (store == NULL || store->table == NULL)
    {
        return;
    }
    insert(store->table, key, value);
}

char *store_get(Store *store, char *key)
{
    if (store == NULL || store->table == NULL)
    {
        return NULL;
    }
    return find(store->table, key);
}

void store_destroy(Store *store)
{
    if (store == NULL)
    {
        return;
    }

    if (store->table != NULL)
    {
        if (store->table->buckets != NULL)
        {
            for (int i = 0; i < store->table->capacity; i++)
            {
                Node *current = store->table->buckets[i];
                while (current != NULL)
                {
                    Node *temp = current;
                    current = current->next;
                    free(temp);
                }
            }

            free(store->table->buckets);
        }

        free(store->table);
    }

    free(store);
}