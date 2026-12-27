#ifndef GRAPH_H
#define GRAPH_H

#include "course.h"
#include <stdbool.h>

typedef struct AdjNode {
    int dest_id;
    struct AdjNode *next;
} AdjNode;

typedef struct CourseGraph {
    int num_courses;
    Course courses[MAX_COURSES];
    bool active[MAX_COURSES];
    AdjNode *adj[MAX_COURSES];     /* prereq_id -> dependent course_id */
    AdjNode *prereqs[MAX_COURSES]; /* course_id -> prerequisite prereq_id */
} CourseGraph;

void graph_init(CourseGraph *g);
void graph_free(CourseGraph *g);

/* Adds a course and returns its assigned id, or -1 if full/duplicate code. */
int graph_add_course(CourseGraph *g, const char *code, const char *title, int credits);

/* Adds directed edge prereq_id -> course_id. Returns false if invalid, duplicate, or creates a cycle. */
bool graph_add_prerequisite(CourseGraph *g, int prereq_id, int course_id);

/* Removes directed edge prereq_id -> course_id. */
bool graph_remove_prerequisite(CourseGraph *g, int prereq_id, int course_id);

/* Checks if target_id is reachable from start_id in the directed graph. */
bool graph_is_reachable(const CourseGraph *g, int start_id, int target_id);

/* Computes topological order using Kahn's algorithm.
 * Returns number of ordered courses; if < active count, a cycle exists. */
int graph_topological_sort(const CourseGraph *g, int out_order[], int max_out);

/* Prints the directed graph adjacency list. */
void graph_print(const CourseGraph *g);

#endif /* GRAPH_H */
