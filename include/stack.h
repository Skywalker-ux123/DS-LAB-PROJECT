#ifndef STACK_H
#define STACK_H

#include "course.h"
#include <stdbool.h>

#define RECENT_STACK_CAP 20

typedef struct RecentStack {
    int items[RECENT_STACK_CAP];
    int top; /* -1 when empty */
} RecentStack;

void stack_init(RecentStack *s);
bool stack_is_empty(const RecentStack *s);
bool stack_is_full(const RecentStack *s);

/* Pushes course_id onto the stack. If already present, moves it to the top. */
void stack_push_recent(RecentStack *s, int course_id);

/* Pops the most recently accessed course_id. Returns false if empty. */
bool stack_pop(RecentStack *s, int *out_course_id);

/* Peeks at the top course_id without removing it. Returns false if empty. */
bool stack_peek(const RecentStack *s, int *out_course_id);

void stack_clear(RecentStack *s);

#endif /* STACK_H */
