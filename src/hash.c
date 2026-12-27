#include "hash.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int str_casecmp(const char *a, const char *b) {
    while (*a && *b) {
        int diff = tolower((unsigned char)*a) - tolower((unsigned char)*b);
        if (diff != 0) {
            return diff;
        }
        a++;
        b++;
    }
    return tolower((unsigned char)*a) - tolower((unsigned char)*b);
}

unsigned int hash_code_str(const char *code) {
    unsigned long hash = 5381;
    for (const unsigned char *p = (const unsigned char *)code; *p != '\0'; p++) {
        hash = ((hash << 5) + hash) + (unsigned long)tolower(*p);
    }
    return (unsigned int)(hash % HASH_TABLE_SIZE);
}

void hash_init(CourseHashTable *ht) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        ht->buckets[i] = NULL;
    }
    ht->count = 0;
}

void hash_free(CourseHashTable *ht) {
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        HashEntry *cur = ht->buckets[i];
        while (cur != NULL) {
            HashEntry *next = cur->next;
            free(cur);
            cur = next;
        }
        ht->buckets[i] = NULL;
    }
    ht->count = 0;
}

bool hash_insert(CourseHashTable *ht, const char *code, int course_id) {
    if (!code || code[0] == '\0') {
        return false;
    }
    unsigned int idx = hash_code_str(code);

    for (HashEntry *cur = ht->buckets[idx]; cur != NULL; cur = cur->next) {
        if (str_casecmp(cur->code, code) == 0) {
            cur->course_id = course_id;
            return true;
        }
    }

    HashEntry *entry = (HashEntry *)malloc(sizeof(HashEntry));
    if (!entry) {
        return false;
    }
    snprintf(entry->code, MAX_CODE_LEN, "%s", code);
    entry->course_id = course_id;
    entry->next = ht->buckets[idx];
    ht->buckets[idx] = entry;
    ht->count++;
    return true;
}

int hash_search(const CourseHashTable *ht, const char *code) {
    if (!code || code[0] == '\0') {
        return -1;
    }
    unsigned int idx = hash_code_str(code);
    for (const HashEntry *cur = ht->buckets[idx]; cur != NULL; cur = cur->next) {
        if (str_casecmp(cur->code, code) == 0) {
            return cur->course_id;
        }
    }
    return -1;
}

bool hash_delete(CourseHashTable *ht, const char *code) {
    if (!code || code[0] == '\0') {
        return false;
    }
    unsigned int idx = hash_code_str(code);
    HashEntry *prev = NULL;
    HashEntry *cur = ht->buckets[idx];
    while (cur != NULL) {
        if (str_casecmp(cur->code, code) == 0) {
            if (prev == NULL) {
                ht->buckets[idx] = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            ht->count--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

void hash_print_stats(const CourseHashTable *ht) {
    int non_empty = 0;
    int max_chain = 0;
    for (int i = 0; i < HASH_TABLE_SIZE; i++) {
        int len = 0;
        for (const HashEntry *cur = ht->buckets[i]; cur != NULL; cur = cur->next) {
            len++;
        }
        if (len > 0) {
            non_empty++;
            if (len > max_chain) {
                max_chain = len;
            }
        }
    }
    printf("Hash Table: %d courses, %d/%d buckets used, max chain length = %d\n",
           ht->count, non_empty, HASH_TABLE_SIZE, max_chain);
}
