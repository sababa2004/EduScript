#ifndef STUDENT_H
#define STUDENT_H

#define MAX_STUDENTS 100
#define MAX_SUBJECTS 20
#define MAX_SEMESTERS 12
#define TEXT_CAPACITY 64

typedef struct {
    char name[TEXT_CAPACITY];
    int marks;
    double credit;
} Subject;

typedef struct {
    int semester;
    Subject subjects[MAX_SUBJECTS];
    int subject_count;
} SemesterRecord;

typedef struct {
    char name[TEXT_CAPACITY];
    long id;
    SemesterRecord semesters[MAX_SEMESTERS];
    int semester_count;
} Student;

Student *find_student(long id);
const char *register_student(const char *name, long id);
const char *assign_marks(Student *student, int semester, const char *subject, long marks, double credit);
const char *calculate_grade(double average, double *gpa);
const char *display_result(long id, int semester);
const char *display_cgpa(long id);

#endif
