#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static bool array_contains(const int arr[], int count, int val) {
    for (int i = 0; i < count; i++) {
        if (arr[i] == val) {
            return true;
        }
    }
    return false;
}

static void array_remove(int arr[], int *count, int val) {
    for (int i = 0; i < *count; i++) {
        if (arr[i] == val) {
            for (int j = i; j < *count - 1; j++) {
                arr[j] = arr[j + 1];
            }
            (*count)--;
            return;
        }
    }
}

void student_list_init(StudentList *list) {
    list->head = NULL;
    list->count = 0;
}

void student_list_free(StudentList *list) {
    StudentNode *cur = list->head;
    while (cur != NULL) {
        StudentNode *next = cur->next;
        free(cur);
        cur = next;
    }
    list->head = NULL;
    list->count = 0;
}

bool student_add(StudentList *list, int student_id, const char *name) {
    if (student_id <= 0 || !name || name[0] == '\0') {
        return false;
    }
    if (student_find(list, student_id) != NULL) {
        return false;
    }

    StudentNode *node = (StudentNode *)malloc(sizeof(StudentNode));
    if (!node) {
        return false;
    }
    node->student_id = student_id;
    snprintf(node->name, MAX_NAME_LEN, "%s", name);
    node->completed_count = 0;
    node->enrolled_count = 0;
    node->next = NULL;

    /* Append at tail to preserve insertion order */
    if (list->head == NULL) {
        list->head = node;
    } else {
        StudentNode *cur = list->head;
        while (cur->next != NULL) {
            cur = cur->next;
        }
        cur->next = node;
    }
    list->count++;
    return true;
}

bool student_remove(StudentList *list, int student_id) {
    StudentNode *prev = NULL;
    StudentNode *cur = list->head;
    while (cur != NULL) {
        if (cur->student_id == student_id) {
            if (prev == NULL) {
                list->head = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            list->count--;
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

StudentNode *student_find(const StudentList *list, int student_id) {
    for (StudentNode *cur = list->head; cur != NULL; cur = cur->next) {
        if (cur->student_id == student_id) {
            return cur;
        }
    }
    return NULL;
}

bool student_meets_prerequisites(const StudentNode *s, const CourseGraph *g, int course_id) {
    if (!s || !g || course_id < 0 || course_id >= g->num_courses || !g->active[course_id]) {
        return false;
    }
    for (const AdjNode *p = g->prereqs[course_id]; p != NULL; p = p->next) {
        if (!array_contains(s->completed_courses, s->completed_count, p->dest_id)) {
            return false;
        }
    }
    return true;
}

int student_enroll(StudentNode *s, const CourseGraph *g, int course_id) {
    if (!s || !g || course_id < 0 || course_id >= g->num_courses || !g->active[course_id]) {
        return 3;
    }
    if (array_contains(s->completed_courses, s->completed_count, course_id) ||
        array_contains(s->enrolled_courses, s->enrolled_count, course_id)) {
        return 1;
    }
    if (!student_meets_prerequisites(s, g, course_id)) {
        return 2;
    }
    if (s->enrolled_count >= MAX_STUDENT_COURSES) {
        return 3;
    }
    s->enrolled_courses[s->enrolled_count++] = course_id;
    return 0;
}

bool student_complete_course(StudentNode *s, int course_id) {
    if (!s || course_id < 0) {
        return false;
    }
    if (array_contains(s->completed_courses, s->completed_count, course_id)) {
        return true;
    }
    if (s->completed_count >= MAX_STUDENT_COURSES) {
        return false;
    }
    array_remove(s->enrolled_courses, &s->enrolled_count, course_id);
    s->completed_courses[s->completed_count++] = course_id;
    return true;
}

static void print_course_codes(const int ids[], int count, const CourseGraph *g) {
    if (count == 0) {
        printf("None");
        return;
    }
    for (int i = 0; i < count; i++) {
        int cid = ids[i];
        if (cid >= 0 && cid < g->num_courses && g->active[cid]) {
            printf("%s%s", g->courses[cid].code, (i + 1 < count) ? ", " : "");
        }
    }
}

void student_list_print(const StudentList *list, const CourseGraph *g) {
    printf("\n--- Registered Students (%d) ---\n", list->count);
    if (list->head == NULL) {
        printf("(No students registered)\n");
        return;
    }
    for (const StudentNode *cur = list->head; cur != NULL; cur = cur->next) {
        printf("ID: %d | Name: %s\n", cur->student_id, cur->name);
        printf("   Completed: ");
        print_course_codes(cur->completed_courses, cur->completed_count, g);
        printf("\n   Enrolled : ");
        print_course_codes(cur->enrolled_courses, cur->enrolled_count, g);
        printf("\n");
    }
}
