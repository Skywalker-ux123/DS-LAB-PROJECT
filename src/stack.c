#include "stack.h"

void stack_init(RecentStack *s) {
    s->top = -1;
}

bool stack_is_empty(const RecentStack *s) {
    return s->top < 0;
}

bool stack_is_full(const RecentStack *s) {
    return s->top >= RECENT_STACK_CAP - 1;
}

void stack_push_recent(RecentStack *s, int course_id) {
    if (course_id < 0) {
        return;
    }

    /* If already in stack, remove it from its current position so it moves to top */
    for (int i = 0; i <= s->top; i++) {
        if (s->items[i] == course_id) {
            for (int j = i; j < s->top; j++) {
                s->items[j] = s->items[j + 1];
            }
            s->top--;
            break;
        }
    }

    /* If full, drop the oldest entry at index 0 */
    if (stack_is_full(s)) {
        for (int j = 0; j < s->top; j++) {
            s->items[j] = s->items[j + 1];
        }
        s->top--;
    }

    s->items[++s->top] = course_id;
}

bool stack_pop(RecentStack *s, int *out_course_id) {
    if (stack_is_empty(s)) {
        return false;
    }
    if (out_course_id) {
        *out_course_id = s->items[s->top];
    }
    s->top--;
    return true;
}

bool stack_peek(const RecentStack *s, int *out_course_id) {
    if (stack_is_empty(s)) {
        return false;
    }
    if (out_course_id) {
        *out_course_id = s->items[s->top];
    }
    return true;
}

void stack_clear(RecentStack *s) {
    s->top = -1;
}
