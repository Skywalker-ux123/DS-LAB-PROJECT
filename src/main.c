#include "graph.h"
#include "hash.h"
#include "stack.h"
#include "student.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Platform {
    CourseGraph graph;
    CourseHashTable hash;
    StudentList students;
    RecentStack recent;
} Platform;

static void read_line(char *buf, size_t size) {
    if (fgets(buf, (int)size, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    size_t len = strlen(buf);
    if (len > 0 && buf[len - 1] == '\n') {
        buf[len - 1] = '\0';
    }
}

static int read_int(const char *prompt) {
    char buf[64];
    printf("%s", prompt);
    read_line(buf, sizeof(buf));
    return atoi(buf);
}

static int add_course_to_platform(Platform *p, const char *code, const char *title, int credits) {
    int id = graph_add_course(&p->graph, code, title, credits);
    if (id >= 0) {
        hash_insert(&p->hash, code, id);
    }
    return id;
}

static void seed_sample_data(Platform *p) {
    int cs101 = add_course_to_platform(p, "CS101", "Intro to Programming", 4);
    int math101 = add_course_to_platform(p, "MATH101", "Discrete Mathematics", 3);
    int cs102 = add_course_to_platform(p, "CS102", "Data Structures", 4);
    int cs201 = add_course_to_platform(p, "CS201", "Algorithms", 4);
    int cs202 = add_course_to_platform(p, "CS202", "Computer Architecture", 3);
    int cs301 = add_course_to_platform(p, "CS301", "Operating Systems", 4);

    graph_add_prerequisite(&p->graph, cs101, cs102);
    graph_add_prerequisite(&p->graph, cs102, cs201);
    graph_add_prerequisite(&p->graph, math101, cs201);
    graph_add_prerequisite(&p->graph, cs101, cs202);
    graph_add_prerequisite(&p->graph, cs102, cs301);
    graph_add_prerequisite(&p->graph, cs202, cs301);

    student_add(&p->students, 1001, "Alice Johnson");
    StudentNode *alice = student_find(&p->students, 1001);
    if (alice) {
        student_complete_course(alice, cs101);
        student_complete_course(alice, math101);
        student_enroll(alice, &p->graph, cs102);
    }

    student_add(&p->students, 1002, "Bob Smith");
    StudentNode *bob = student_find(&p->students, 1002);
    if (bob) {
        student_complete_course(bob, cs101);
    }
}

static void handle_add_course(Platform *p) {
    char code[MAX_CODE_LEN];
    char title[MAX_TITLE_LEN];

    printf("Enter course code (e.g., CS401): ");
    read_line(code, sizeof(code));
    printf("Enter course title: ");
    read_line(title, sizeof(title));
    int credits = read_int("Enter credits: ");

    int id = add_course_to_platform(p, code, title, credits);
    if (id < 0) {
        printf("Failed to add course (duplicate code, invalid input, or capacity full).\n");
    } else {
        printf("Course [%s] '%s' added (ID=%d).\n", code, title, id);
    }
}

static void handle_add_prerequisite(Platform *p) {
    char prereq_code[MAX_CODE_LEN];
    char course_code[MAX_CODE_LEN];

    printf("Enter prerequisite course code: ");
    read_line(prereq_code, sizeof(prereq_code));
    printf("Enter target course code: ");
    read_line(course_code, sizeof(course_code));

    int prereq_id = hash_search(&p->hash, prereq_code);
    int course_id = hash_search(&p->hash, course_code);

    if (prereq_id < 0 || course_id < 0) {
        printf("One or both course codes were not found.\n");
        return;
    }

    if (graph_add_prerequisite(&p->graph, prereq_id, course_id)) {
        printf("Added prerequisite: %s -> %s\n",
               p->graph.courses[prereq_id].code, p->graph.courses[course_id].code);
    } else {
        printf("Could not add prerequisite (already exists, self-loop, or would create a cycle).\n");
    }
}

static void handle_topological_sort(const Platform *p) {
    int order[MAX_COURSES];
    int count = graph_topological_sort(&p->graph, order, MAX_COURSES);
    int active_count = 0;
    for (int i = 0; i < p->graph.num_courses; i++) {
        if (p->graph.active[i]) {
            active_count++;
        }
    }

    printf("\n--- Recommended Course Order (Topological Sort) ---\n");
    if (count < active_count) {
        printf("Warning: Cycle detected in prerequisites! Partial order:\n");
    }
    for (int i = 0; i < count; i++) {
        const Course *c = &p->graph.courses[order[i]];
        printf("%2d. [%s] %s (%d cr)\n", i + 1, c->code, c->title, c->credits);
    }
}

static void handle_search_course(Platform *p) {
    char code[MAX_CODE_LEN];
    printf("Enter course code to search: ");
    read_line(code, sizeof(code));

    int id = hash_search(&p->hash, code);
    if (id < 0 || !p->graph.active[id]) {
        printf("Course '%s' not found in hash table.\n", code);
        return;
    }

    const Course *c = &p->graph.courses[id];
    printf("Found: [%s] %s (%d credits) [bucket #%u]\n",
           c->code, c->title, c->credits, hash_code_str(code));

    printf("Prerequisites: ");
    if (p->graph.prereqs[id] == NULL) {
        printf("None\n");
    } else {
        for (const AdjNode *pr = p->graph.prereqs[id]; pr != NULL; pr = pr->next) {
            printf("%s%s", p->graph.courses[pr->dest_id].code, pr->next ? ", " : "\n");
        }
    }

    stack_push_recent(&p->recent, id);
    printf("-> Added [%s] to recently accessed courses stack.\n", c->code);
}

static void handle_recent_stack(Platform *p) {
    printf("\n--- Recently Accessed Courses (Stack, Top -> Bottom) ---\n");
    if (stack_is_empty(&p->recent)) {
        printf("(Stack is empty. Search for a course to record access.)\n");
        return;
    }
    for (int i = p->recent.top; i >= 0; i--) {
        int cid = p->recent.items[i];
        const Course *c = &p->graph.courses[cid];
        printf("%s [%s] %s\n", (i == p->recent.top) ? "TOP ->" : "      ", c->code, c->title);
    }

    int choice = read_int("1) Pop most recent  0) Back: ");
    if (choice == 1) {
        int popped_id = -1;
        if (stack_pop(&p->recent, &popped_id)) {
            printf("Popped [%s] from recent stack.\n", p->graph.courses[popped_id].code);
        }
    }
}

static void handle_student_menu(Platform *p) {
    while (1) {
        printf("\n--- Student Management (Linked List) ---\n");
        printf("1. Add Student\n");
        printf("2. Remove Student\n");
        printf("3. Enroll Student in Course (checks prerequisites)\n");
        printf("4. Mark Course Completed for Student\n");
        printf("5. View All Students\n");
        printf("0. Back to Main Menu\n");
        int choice = read_int("Choice: ");

        if (choice == 0) {
            break;
        } else if (choice == 1) {
            int sid = read_int("Enter student ID (positive integer): ");
            char name[MAX_NAME_LEN];
            printf("Enter student name: ");
            read_line(name, sizeof(name));
            if (student_add(&p->students, sid, name)) {
                printf("Student '%s' (ID=%d) added.\n", name, sid);
            } else {
                printf("Failed to add student (invalid or duplicate ID).\n");
            }
        } else if (choice == 2) {
            int sid = read_int("Enter student ID to remove: ");
            if (student_remove(&p->students, sid)) {
                printf("Student ID=%d removed.\n", sid);
            } else {
                printf("Student ID=%d not found.\n", sid);
            }
        } else if (choice == 3) {
            int sid = read_int("Enter student ID: ");
            StudentNode *s = student_find(&p->students, sid);
            if (!s) {
                printf("Student ID=%d not found.\n", sid);
                continue;
            }
            char code[MAX_CODE_LEN];
            printf("Enter course code to enroll: ");
            read_line(code, sizeof(code));
            int cid = hash_search(&p->hash, code);
            if (cid < 0) {
                printf("Course '%s' not found.\n", code);
                continue;
            }
            int res = student_enroll(s, &p->graph, cid);
            if (res == 0) {
                printf("Enrolled %s in [%s].\n", s->name, p->graph.courses[cid].code);
                stack_push_recent(&p->recent, cid);
            } else if (res == 1) {
                printf("Student is already enrolled in or has completed [%s].\n",
                       p->graph.courses[cid].code);
            } else if (res == 2) {
                printf("Cannot enroll: missing prerequisites for [%s].\n",
                       p->graph.courses[cid].code);
            } else {
                printf("Enrollment failed.\n");
            }
        } else if (choice == 4) {
            int sid = read_int("Enter student ID: ");
            StudentNode *s = student_find(&p->students, sid);
            if (!s) {
                printf("Student ID=%d not found.\n", sid);
                continue;
            }
            char code[MAX_CODE_LEN];
            printf("Enter course code completed: ");
            read_line(code, sizeof(code));
            int cid = hash_search(&p->hash, code);
            if (cid < 0) {
                printf("Course '%s' not found.\n", code);
                continue;
            }
            if (student_complete_course(s, cid)) {
                printf("Marked [%s] completed for %s.\n", p->graph.courses[cid].code, s->name);
            } else {
                printf("Could not mark course completed.\n");
            }
        } else if (choice == 5) {
            student_list_print(&p->students, &p->graph);
        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main(void) {
    Platform platform;
    graph_init(&platform.graph);
    hash_init(&platform.hash);
    student_list_init(&platform.students);
    stack_init(&platform.recent);

    seed_sample_data(&platform);

    printf("==================================================\n");
    printf("   Learning Platform - Course & Prerequisite Mgr  \n");
    printf("==================================================\n");
    printf("Loaded 6 sample courses and 2 sample students.\n");

    while (1) {
        printf("\n--- Main Menu ---\n");
        printf("1. Add Course\n");
        printf("2. Add Prerequisite Dependency (Directed Graph)\n");
        printf("3. View Course Dependency Graph\n");
        printf("4. Determine Course Order (Topological Sort)\n");
        printf("5. Search Course by Code (Hash Table)\n");
        printf("6. View/Pop Recently Accessed Courses (Stack)\n");
        printf("7. Manage Students (Linked List)\n");
        printf("8. Hash Table Stats\n");
        printf("0. Exit\n");

        int choice = read_int("Select option: ");
        switch (choice) {
            case 0:
                graph_free(&platform.graph);
                hash_free(&platform.hash);
                student_list_free(&platform.students);
                printf("Goodbye!\n");
                return 0;
            case 1:
                handle_add_course(&platform);
                break;
            case 2:
                handle_add_prerequisite(&platform);
                break;
            case 3:
                graph_print(&platform.graph);
                break;
            case 4:
                handle_topological_sort(&platform);
                break;
            case 5:
                handle_search_course(&platform);
                break;
            case 6:
                handle_recent_stack(&platform);
                break;
            case 7:
                handle_student_menu(&platform);
                break;
            case 8:
                hash_print_stats(&platform.hash);
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
}
