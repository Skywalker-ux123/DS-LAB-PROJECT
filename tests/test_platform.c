#include "graph.h"
#include "hash.h"
#include "stack.h"
#include "student.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static int index_of(const int arr[], int n, int target) {
    for (int i = 0; i < n; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    return -1;
}

static void test_graph_and_topological_sort(void) {
    CourseGraph g;
    graph_init(&g);

    int c1 = graph_add_course(&g, "CS101", "Intro CS", 4);
    int c2 = graph_add_course(&g, "CS102", "Data Structures", 4);
    int c3 = graph_add_course(&g, "MATH101", "Discrete Math", 3);
    int c4 = graph_add_course(&g, "CS201", "Algorithms", 4);

    assert(c1 >= 0 && c2 >= 0 && c3 >= 0 && c4 >= 0);
    assert(graph_add_course(&g, "cs101", "Duplicate", 3) == -1);

    assert(graph_add_prerequisite(&g, c1, c2));
    assert(graph_add_prerequisite(&g, c2, c4));
    assert(graph_add_prerequisite(&g, c3, c4));

    /* Cycle detection: c4 -> c1 should be rejected */
    assert(!graph_add_prerequisite(&g, c4, c1));
    /* Self-loop rejected */
    assert(!graph_add_prerequisite(&g, c1, c1));
    /* Duplicate edge rejected */
    assert(!graph_add_prerequisite(&g, c1, c2));

    int order[MAX_COURSES];
    int count = graph_topological_sort(&g, order, MAX_COURSES);
    assert(count == 4);
    assert(index_of(order, count, c1) < index_of(order, count, c2));
    assert(index_of(order, count, c2) < index_of(order, count, c4));
    assert(index_of(order, count, c3) < index_of(order, count, c4));

    graph_free(&g);
    printf("[PASS] test_graph_and_topological_sort\n");
}

static void test_hash_table(void) {
    CourseHashTable ht;
    hash_init(&ht);

    assert(hash_insert(&ht, "CS101", 0));
    assert(hash_insert(&ht, "CS102", 1));
    assert(hash_insert(&ht, "MATH101", 2));
    assert(ht.count == 3);

    /* Case-insensitive lookup */
    assert(hash_search(&ht, "cs101") == 0);
    assert(hash_search(&ht, "CS102") == 1);
    assert(hash_search(&ht, "math101") == 2);
    assert(hash_search(&ht, "UNKNOWN") == -1);

    assert(hash_delete(&ht, "CS102"));
    assert(hash_search(&ht, "CS102") == -1);
    assert(ht.count == 2);

    hash_free(&ht);
    printf("[PASS] test_hash_table\n");
}

static void test_recent_stack(void) {
    RecentStack s;
    stack_init(&s);
    assert(stack_is_empty(&s));

    stack_push_recent(&s, 10);
    stack_push_recent(&s, 20);
    stack_push_recent(&s, 30);

    int top_val = -1;
    assert(stack_peek(&s, &top_val) && top_val == 30);

    /* Re-accessing 10 moves it to top */
    stack_push_recent(&s, 10);
    assert(stack_peek(&s, &top_val) && top_val == 10);

    int popped = -1;
    assert(stack_pop(&s, &popped) && popped == 10);
    assert(stack_pop(&s, &popped) && popped == 30);
    assert(stack_pop(&s, &popped) && popped == 20);
    assert(stack_is_empty(&s));

    printf("[PASS] test_recent_stack\n");
}

static void test_student_linked_list(void) {
    CourseGraph g;
    graph_init(&g);
    int cs101 = graph_add_course(&g, "CS101", "Intro CS", 4);
    int cs102 = graph_add_course(&g, "CS102", "Data Structures", 4);
    assert(graph_add_prerequisite(&g, cs101, cs102));

    StudentList list;
    student_list_init(&list);

    assert(student_add(&list, 1, "Alice"));
    assert(student_add(&list, 2, "Bob"));
    assert(!student_add(&list, 1, "Duplicate"));
    assert(list.count == 2);

    StudentNode *alice = student_find(&list, 1);
    assert(alice != NULL && strcmp(alice->name, "Alice") == 0);

    /* Cannot enroll in CS102 before completing CS101 */
    assert(student_enroll(alice, &g, cs102) == 2);

    /* Enroll and complete CS101, then enroll in CS102 */
    assert(student_enroll(alice, &g, cs101) == 0);
    assert(student_complete_course(alice, cs101));
    assert(student_enroll(alice, &g, cs102) == 0);

    assert(student_remove(&list, 2));
    assert(student_find(&list, 2) == NULL);
    assert(list.count == 1);

    student_list_free(&list);
    graph_free(&g);
    printf("[PASS] test_student_linked_list\n");
}

int main(void) {
    test_graph_and_topological_sort();
    test_hash_table();
    test_recent_stack();
    test_student_linked_list();
    printf("All unit tests passed!\n");
    return 0;
}
