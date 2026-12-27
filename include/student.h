#ifndef STUDENT_H
#define STUDENT_H

#include "course.h"
#include "graph.h"
#include <stdbool.h>

#define MAX_STUDENT_COURSES 32

typedef struct StudentNode {
    int student_id;
    char name[MAX_NAME_LEN];
    int completed_courses[MAX_STUDENT_COURSES];
    int completed_count;
    int enrolled_courses[MAX_STUDENT_COURSES];
    int enrolled_count;
    struct StudentNode *next;
} StudentNode;

typedef struct StudentList {
    StudentNode *head;
    int count;
} StudentList;

void student_list_init(StudentList *list);
void student_list_free(StudentList *list);

/* Adds a new student to the linked list. Returns false on duplicate ID or allocation failure. */
bool student_add(StudentList *list, int student_id, const char *name);

/* Removes a student by ID. Returns false if not found. */
bool student_remove(StudentList *list, int student_id);

/* Finds a student node by ID, or NULL if not found. */
StudentNode *student_find(const StudentList *list, int student_id);

/* Checks whether a student has completed all prerequisites for course_id. */
bool student_meets_prerequisites(const StudentNode *s, const CourseGraph *g, int course_id);

/* Enrolls a student in course_id if prerequisites are satisfied.
 * Returns: 0 = success, 1 = already enrolled/completed, 2 = missing prerequisites, 3 = full/invalid */
int student_enroll(StudentNode *s, const CourseGraph *g, int course_id);

/* Marks an enrolled course (or direct course) as completed. */
bool student_complete_course(StudentNode *s, int course_id);

/* Prints all students and their course progress. */
void student_list_print(const StudentList *list, const CourseGraph *g);

#endif /* STUDENT_H */
