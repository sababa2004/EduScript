#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define MAX_SUBJECTS 20
#define TEXT_CAPACITY 64

typedef struct {
    char name[TEXT_CAPACITY];
    int marks;
} Subject;

typedef struct {
    char name[TEXT_CAPACITY];
    long id;
    Subject subjects[MAX_SUBJECTS];
    int subject_count;
} Student;

Student *find_student(long id);
const char *register_student(const char *name, long id);
const char *assign_marks(Student *student, const char *subject, long marks);
const char *calculate_grade(double average, double *gpa);
const char *display_result(long id);

#endif
