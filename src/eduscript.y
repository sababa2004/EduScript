%code requires {
#include "student.h"
}

%{
#include <stdio.h>
#include "student.h"

int yylex(void);
void yyerror(const char *message);
int had_error = 0;
static Student *marks_student;
static int current_semester = 1;

static void report_semantic_error(int line, const char *message)
{
    if (message != NULL) {
        fprintf(stderr, "Line %d: semantic error: %s\n", line, message);
        had_error = 1;
    }
}
%}

%define parse.error detailed
%define parse.lac full
%locations

%union {
    long number;
    double real;
    char text[TEXT_CAPACITY];
}

%token STUDENT MARKS RESULT ID SEMESTER CGPA CREDIT
%token <number> INTEGER "integer"
%token <real> REAL "decimal"
%token <text> STRING "quoted name" IDENTIFIER "identifier"

%%

program:
    statement_list
;

statement_list:
    %empty
  | statement_list statement
;

statement:
    student_declaration
  | marks_declaration
  | result_statement
  | semester_statement
  | cgpa_statement
  | IDENTIFIER {
        fprintf(stderr, "Line %d: syntax error: unknown command '%s'\n",
                @1.first_line, $1);
        YYABORT;
    }
;

student_declaration:
    STUDENT STRING ID INTEGER ';' {
        report_semantic_error(@1.first_line, register_student($2, $4));
    }
;

marks_declaration:
    marks_header '{' subject_list '}'
;

marks_header:
    MARKS INTEGER {
        marks_student = find_student($2);
        if (marks_student == NULL)
            report_semantic_error(@2.first_line, "unknown student ID in MARKS");
    }
;

semester_statement:
    SEMESTER INTEGER ';' {
        if ($2 < 1 || $2 > MAX_SEMESTERS)
            report_semantic_error(@2.first_line, "semester must be between 1 and 12");
        else
            current_semester = (int)$2;
    }
;

subject_list:
    subject_assignment
  | subject_list subject_assignment
;

subject_assignment:
    IDENTIFIER '=' INTEGER ';' {
        if (marks_student != NULL)
            report_semantic_error(@3.first_line, assign_marks(marks_student, current_semester, $1, $3, 3.0));
    }
  | IDENTIFIER '=' INTEGER CREDIT INTEGER ';' {
        if (marks_student != NULL)
            report_semantic_error(@3.first_line, assign_marks(marks_student, current_semester, $1, $3, (double)$5));
    }
  | IDENTIFIER '=' INTEGER CREDIT REAL ';' {
        if (marks_student != NULL)
            report_semantic_error(@3.first_line, assign_marks(marks_student, current_semester, $1, $3, $5));
    }
;

result_statement:
    RESULT INTEGER ';' {
        report_semantic_error(@2.first_line, display_result($2, current_semester));
    }
;

cgpa_statement:
    CGPA INTEGER ';' {
        report_semantic_error(@2.first_line, display_cgpa($2));
    }
;

%%

void yyerror(const char *message)
{
    fprintf(stderr, "Line %d: %s\n", yylloc.first_line, message);
    had_error = 1;
}

