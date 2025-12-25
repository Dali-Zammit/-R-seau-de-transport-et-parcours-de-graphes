#ifndef HASH_H
#define HASH_H

typedef struct HashNode {
    char* key;              // nom de station
    int value;              // id de station
    struct HashNode* next;  // collisions
} HashNode;

typedef struct HashTable {
    HashNode** buckets;
    int size;
} HashTable;

HashTable* hash_create(int size);
void hash_insert(HashTable* ht, const char* key, int value);
int hash_search(HashTable* ht, const char* key);
void hash_free(HashTable* ht);

#endif
