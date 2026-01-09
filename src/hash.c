#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "hash.h"

/*
 - Table de hachage simple avec chaînage pour permettre
 - une recherche efficace des stations par nom.
 */
static unsigned long hash_function(const char* str) {
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;

    return hash;
}

/* strdup conforme au C standard */
static char* strdup_safe(const char* s) {
    char* p = malloc(strlen(s) + 1);
    if (!p) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    strcpy(p, s);
    return p;
}

HashTable* hash_create(int size) {
    HashTable* ht = malloc(sizeof(HashTable));
    if (!ht)
        return NULL;

    ht->size = size;
    ht->buckets = calloc(size, sizeof(HashNode*));
    if (!ht->buckets) {
        free(ht);
        return NULL;
    }

    return ht;
}

void hash_insert(HashTable* ht, const char* key, int value) {
    if (!ht || !key)
        return;

    unsigned long index = hash_function(key) % ht->size;

    HashNode* node = malloc(sizeof(HashNode));
    if (!node)
        return;

    node->key = strdup_safe(key);   /* 🔴 FIX CRITIQUE */
    node->value = value;
    node->next = ht->buckets[index];

    ht->buckets[index] = node;
}

int hash_search(HashTable* ht, const char* key) {
    if (!ht || !key)
        return -1;

    unsigned long index = hash_function(key) % ht->size;
    HashNode* node = ht->buckets[index];

    while (node) {
        if (strcmp(node->key, key) == 0)
            return node->value;
        node = node->next;
    }

    return -1;
}

void hash_free(HashTable* ht) {
    if (!ht)
        return;

    for (int i = 0; i < ht->size; i++) {
        HashNode* node = ht->buckets[i];
        while (node) {
            HashNode* tmp = node;
            node = node->next;
            free(tmp->key);
            free(tmp);
        }
    }

    free(ht->buckets);
    free(ht);
}
