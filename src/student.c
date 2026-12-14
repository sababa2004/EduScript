#include "student.h"
#include <stdio.h>
#include <string.h>

static Student students[MAX_STUDENTS];
static int student_count;

Student *find_student(long id)
{
    for (int i = 0; i < student_count; i++)
        if (students[i].id == id) return &students[i];
    return NULL;
}

static SemesterRecord *find_semester(Student *student, int semester, int create)
{
    for (int i = 0; i < student->semester_count; i++)
        if (student->semesters[i].semester == semester) return &student->semesters[i];
    if (!create || student->semester_count == MAX_SEMESTERS) return NULL;
    SemesterRecord *record = &student->semesters[student->semester_count++];
    record->semester = semester;
    record->subject_count = 0;
    return record;
}

const char *register_student(const char *name, long id)
{
    if (find_student(id) != NULL) return "duplicate student ID";
    if (student_count == MAX_STUDENTS) return "student limit reached";
    if (strlen(name) >= TEXT_CAPACITY) return "student name too long";
    Student *student = &students[student_count++];
    strcpy(student->name, name);
    student->id = id;
    student->semester_count = 0;
    printf("Registered %s (ID %ld)\n", name, id);
    return NULL;
}

const char *assign_marks(Student *student, int semester, const char *subject, long marks, double credit)
{
    if (student == NULL) return "unknown student ID in MARKS";
    if (marks < 0 || marks > 100) return "marks must be between 0 and 100";
    if (credit <= 0 || credit > 6) return "credit must be greater than 0 and at most 6";
    SemesterRecord *record = find_semester(student, semester, 1);
    if (record == NULL) return "semester limit reached";
    for (int i = 0; i < record->subject_count; i++)
        if (strcmp(record->subjects[i].name, subject) == 0) return "duplicate subject for student in semester";
    if (record->subject_count == MAX_SUBJECTS) return "subject limit reached";
    if (strlen(subject) >= TEXT_CAPACITY) return "subject name too long";
    Subject *entry = &record->subjects[record->subject_count++];
    strcpy(entry->name, subject);
    entry->marks = (int)marks;
    entry->credit = credit;
    return NULL;
}

const char *calculate_grade(double average, double *gpa)
{
    if (average >= 80) { *gpa = 4.0; return "A+"; }
    if (average >= 75) { *gpa = 3.75; return "A"; }
    if (average >= 70) { *gpa = 3.5; return "A-"; }
    if (average >= 65) { *gpa = 3.25; return "B+"; }
    if (average >= 60) { *gpa = 3.0; return "B"; }
    if (average >= 55) { *gpa = 2.75; return "B-"; }
    if (average >= 50) { *gpa = 2.5; return "C+"; }
    if (average >= 45) { *gpa = 2.25; return "C"; }
    if (average >= 40) { *gpa = 2.0; return "D"; }
    *gpa = 0.0;
    return "F";
}

static double record_points(const SemesterRecord *record, double *credits)
{
    double points = 0;
    *credits = 0;
    for (int i = 0; i < record->subject_count; i++) {
        double grade_point;
        calculate_grade(record->subjects[i].marks, &grade_point);
        points += grade_point * record->subjects[i].credit;
        *credits += record->subjects[i].credit;
    }
    return points;
}

const char *display_result(long id, int semester)
{
    Student *student = find_student(id);
    if (student == NULL) return "unknown student ID in RESULT";
    SemesterRecord *record = find_semester(student, semester, 0);
    printf("Result for %s (ID %ld, Semester %d)\n", student->name, id, semester);
    if (record == NULL || record->subject_count == 0) { puts("  No marks available."); return NULL; }
    for (int i = 0; i < record->subject_count; i++)
        printf("  %s: %d (%.2f credits)\n", record->subjects[i].name, record->subjects[i].marks, record->subjects[i].credit);
    double credits;
    double points = record_points(record, &credits);
    printf("  SGPA: %.2f\n  Semester credits: %.2f\n", points / credits, credits);
    return NULL;
}

const char *display_cgpa(long id)
{
    Student *student = find_student(id);
    if (student == NULL) return "unknown student ID in CGPA";
    double points = 0, credits = 0;
    for (int i = 0; i < student->semester_count; i++) {
        double semester_credits;
        points += record_points(&student->semesters[i], &semester_credits);
        credits += semester_credits;
    }
    if (credits == 0) { printf("CGPA for %s (ID %ld): No marks available.\n", student->name, id); return NULL; }
    printf("CGPA for %s (ID %ld): %.2f\n", student->name, id, points / credits);
    return NULL;
}
