#ifndef COURSE_H
#define COURSE_H

#define MAX_CODE_LEN 16
#define MAX_TITLE_LEN 80
#define MAX_NAME_LEN 64
#define MAX_COURSES 128

typedef struct Course {
    int id;
    char code[MAX_CODE_LEN];
    char title[MAX_TITLE_LEN];
    int credits;
} Course;

#endif /* COURSE_H */
