#ifndef HASH_H
#define HASH_H

#include "course.h"
#include <stdbool.h>

#define HASH_TABLE_SIZE 101

typedef struct HashEntry {
    char code[MAX_CODE_LEN];
    int course_id;
    struct HashEntry *next;
} HashEntry;

typedef struct CourseHashTable {
    HashEntry *buckets[HASH_TABLE_SIZE];
    int count;
} CourseHashTable;

void hash_init(CourseHashTable *ht);
void hash_free(CourseHashTable *ht);
unsigned int hash_code_str(const char *code);

/* Inserts or updates a course code -> course_id mapping. */
bool hash_insert(CourseHashTable *ht, const char *code, int course_id);

/* Searches for a course by code (case-insensitive). Returns course_id or -1 if not found. */
int hash_search(const CourseHashTable *ht, const char *code);

/* Removes a course code from the hash table. */
bool hash_delete(CourseHashTable *ht, const char *code);

/* Prints hash table bucket distribution for inspection. */
void hash_print_stats(const CourseHashTable *ht);

#endif /* HASH_H */
