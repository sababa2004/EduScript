#include "student.h"

#include <stdio.h>
#include <string.h>

static Student students[MAX_STUDENTS];
static int student_count;

Student *find_student(long id)
{
    for (int i = 0; i < student_count; i++) {
        if (students[i].id == id)
            return &students[i];
    }
    return NULL;
}

const char *register_student(const char *name, long id)
{
    if (find_student(id) != NULL)
        return "duplicate student ID";
    if (student_count == MAX_STUDENTS)
        return "student limit reached";
    if (strlen(name) >= TEXT_CAPACITY)
        return "student name too long";

    Student *student = &students[student_count];
    strcpy(student->name, name);
    student->id = id;
    student->subject_count = 0;
    student_count++;

    printf("Registered %s (ID %ld)\n", name, id);
    return NULL;
}

const char *assign_marks(Student *student, const char *subject, long marks)
{
    if (student == NULL)
        return "unknown student ID in MARKS";
    if (marks < 0 || marks > 100)
        return "marks must be between 0 and 100";
    for (int i = 0; i < student->subject_count; i++) {
        if (strcmp(student->subjects[i].name, subject) == 0)
            return "duplicate subject for student";
    }
    if (student->subject_count == MAX_SUBJECTS)
        return "subject limit reached";
    if (strlen(subject) >= TEXT_CAPACITY)
        return "subject name too long";

    Subject *entry = &student->subjects[student->subject_count];
    strcpy(entry->name, subject);
    entry->marks = (int)marks;
    student->subject_count++;
    return NULL;
}

const char *calculate_grade(double average, double *gpa)
{
    /* GPA is based on the unrounded overall average. */
    /* BUBT's published 4.00 grading scale is used for this project. */
    if (average >= 80) {
        *gpa = 4.0;
        return "A+";
    }
    if (average >= 75) {
        *gpa = 3.75;
        return "A";
    }
    if (average >= 70) {
        *gpa = 3.5;
        return "A-";
    }
    if (average >= 65) {
        *gpa = 3.25;
        return "B+";
    }
    if (average >= 60) {
        *gpa = 3.0;
        return "B";
    }
    if (average >= 55) {
        *gpa = 2.75;
        return "B-";
    }
    if (average >= 50) {
        *gpa = 2.5;
        return "C+";
    }
    if (average >= 45) {
        *gpa = 2.25;
        return "C";
    }
    if (average >= 40) {
        *gpa = 2.0;
        return "D";
    }
    *gpa = 0.0;
    return "F";
}

const char *display_result(long id)
{
    Student *student = find_student(id);
    if (student == NULL)
        return "unknown student ID in RESULT";

    printf("Result for %s (ID %ld)\n", student->name, id);
    if (student->subject_count == 0) {
        puts("  No marks available.");
        return NULL;
    }

    int total = 0;
    for (int i = 0; i < student->subject_count; i++) {
        const Subject *subject = &student->subjects[i];
        printf("  %s: %d\n", subject->name, subject->marks);
        total += subject->marks;
    }

    double average = (double)total / student->subject_count;
    double gpa;
    const char *grade = calculate_grade(average, &gpa);
    printf("  Total: %d\n  Average: %.2f\n  Grade: %s\n  GPA: %.2f\n",
           total, average, grade, gpa);
    return NULL;
}
