#include "graph.h"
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

static bool adj_contains(const AdjNode *head, int dest_id) {
    for (const AdjNode *cur = head; cur != NULL; cur = cur->next) {
        if (cur->dest_id == dest_id) {
            return true;
        }
    }
    return false;
}

static bool adj_prepend(AdjNode **head, int dest_id) {
    AdjNode *node = (AdjNode *)malloc(sizeof(AdjNode));
    if (!node) {
        return false;
    }
    node->dest_id = dest_id;
    node->next = *head;
    *head = node;
    return true;
}

static bool adj_remove(AdjNode **head, int dest_id) {
    AdjNode *prev = NULL;
    AdjNode *cur = *head;
    while (cur != NULL) {
        if (cur->dest_id == dest_id) {
            if (prev == NULL) {
                *head = cur->next;
            } else {
                prev->next = cur->next;
            }
            free(cur);
            return true;
        }
        prev = cur;
        cur = cur->next;
    }
    return false;
}

static void adj_free_list(AdjNode **head) {
    AdjNode *cur = *head;
    while (cur != NULL) {
        AdjNode *next = cur->next;
        free(cur);
        cur = next;
    }
    *head = NULL;
}

void graph_init(CourseGraph *g) {
    g->num_courses = 0;
    for (int i = 0; i < MAX_COURSES; i++) {
        g->active[i] = false;
        g->adj[i] = NULL;
        g->prereqs[i] = NULL;
    }
}

void graph_free(CourseGraph *g) {
    for (int i = 0; i < MAX_COURSES; i++) {
        adj_free_list(&g->adj[i]);
        adj_free_list(&g->prereqs[i]);
        g->active[i] = false;
    }
    g->num_courses = 0;
}

int graph_add_course(CourseGraph *g, const char *code, const char *title, int credits) {
    if (!code || !title || code[0] == '\0' || credits <= 0) {
        return -1;
    }
    if (g->num_courses >= MAX_COURSES) {
        return -1;
    }

    for (int i = 0; i < g->num_courses; i++) {
        if (g->active[i] && str_casecmp(g->courses[i].code, code) == 0) {
            return -1; /* Duplicate course code */
        }
    }

    int id = g->num_courses++;
    g->active[id] = true;
    g->courses[id].id = id;
    snprintf(g->courses[id].code, MAX_CODE_LEN, "%s", code);
    snprintf(g->courses[id].title, MAX_TITLE_LEN, "%s", title);
    g->courses[id].credits = credits;
    return id;
}

bool graph_is_reachable(const CourseGraph *g, int start_id, int target_id) {
    if (start_id < 0 || start_id >= g->num_courses || !g->active[start_id]) {
        return false;
    }
    if (target_id < 0 || target_id >= g->num_courses || !g->active[target_id]) {
        return false;
    }

    bool visited[MAX_COURSES] = {false};
    int queue[MAX_COURSES];
    int front = 0, back = 0;

    visited[start_id] = true;
    queue[back++] = start_id;

    while (front < back) {
        int u = queue[front++];
        if (u == target_id) {
            return true;
        }
        for (const AdjNode *cur = g->adj[u]; cur != NULL; cur = cur->next) {
            int v = cur->dest_id;
            if (g->active[v] && !visited[v]) {
                visited[v] = true;
                queue[back++] = v;
            }
        }
    }
    return false;
}

bool graph_add_prerequisite(CourseGraph *g, int prereq_id, int course_id) {
    if (prereq_id < 0 || prereq_id >= g->num_courses || !g->active[prereq_id]) {
        return false;
    }
    if (course_id < 0 || course_id >= g->num_courses || !g->active[course_id]) {
        return false;
    }
    if (prereq_id == course_id) {
        return false;
    }
    if (adj_contains(g->adj[prereq_id], course_id)) {
        return false; /* Already exists */
    }
    /* Adding prereq_id -> course_id creates a cycle iff prereq_id is reachable from course_id */
    if (graph_is_reachable(g, course_id, prereq_id)) {
        return false;
    }

    if (!adj_prepend(&g->adj[prereq_id], course_id)) {
        return false;
    }
    if (!adj_prepend(&g->prereqs[course_id], prereq_id)) {
        adj_remove(&g->adj[prereq_id], course_id);
        return false;
    }
    return true;
}

bool graph_remove_prerequisite(CourseGraph *g, int prereq_id, int course_id) {
    if (prereq_id < 0 || prereq_id >= g->num_courses || !g->active[prereq_id]) {
        return false;
    }
    if (course_id < 0 || course_id >= g->num_courses || !g->active[course_id]) {
        return false;
    }
    bool r1 = adj_remove(&g->adj[prereq_id], course_id);
    bool r2 = adj_remove(&g->prereqs[course_id], prereq_id);
    return r1 && r2;
}

int graph_topological_sort(const CourseGraph *g, int out_order[], int max_out) {
    int in_degree[MAX_COURSES] = {0};
    int active_count = 0;

    for (int i = 0; i < g->num_courses; i++) {
        if (!g->active[i]) {
            continue;
        }
        active_count++;
        for (const AdjNode *cur = g->adj[i]; cur != NULL; cur = cur->next) {
            if (g->active[cur->dest_id]) {
                in_degree[cur->dest_id]++;
            }
        }
    }

    int queue[MAX_COURSES];
    int front = 0, back = 0;
    for (int i = 0; i < g->num_courses; i++) {
        if (g->active[i] && in_degree[i] == 0) {
            queue[back++] = i;
        }
    }

    int count = 0;
    while (front < back && count < max_out) {
        int u = queue[front++];
        out_order[count++] = u;

        for (const AdjNode *cur = g->adj[u]; cur != NULL; cur = cur->next) {
            int v = cur->dest_id;
            if (g->active[v]) {
                in_degree[v]--;
                if (in_degree[v] == 0) {
                    queue[back++] = v;
                }
            }
        }
    }

    (void)active_count;
    return count;
}

void graph_print(const CourseGraph *g) {
    printf("\n--- Course Dependency Graph ---\n");
    if (g->num_courses == 0) {
        printf("(No courses available)\n");
        return;
    }
    for (int i = 0; i < g->num_courses; i++) {
        if (!g->active[i]) {
            continue;
        }
        printf("[%s] %s (%d cr)\n", g->courses[i].code, g->courses[i].title, g->courses[i].credits);
        printf("   Prerequisites: ");
        if (g->prereqs[i] == NULL) {
            printf("None");
        } else {
            for (const AdjNode *p = g->prereqs[i]; p != NULL; p = p->next) {
                printf("%s%s", g->courses[p->dest_id].code, p->next ? ", " : "");
            }
        }
        printf("\n   Unlocks      : ");
        if (g->adj[i] == NULL) {
            printf("None");
        } else {
            for (const AdjNode *d = g->adj[i]; d != NULL; d = d->next) {
                printf("%s%s", g->courses[d->dest_id].code, d->next ? ", " : "");
            }
        }
        printf("\n");
    }
}
