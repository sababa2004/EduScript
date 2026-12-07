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
    char text[TEXT_CAPACITY];
}

%token STUDENT MARKS RESULT ID
%token <number> INTEGER "integer"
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

subject_list:
    subject_assignment
  | subject_list subject_assignment
;

subject_assignment:
    IDENTIFIER '=' INTEGER ';' {
        if (marks_student != NULL)
            report_semantic_error(@3.first_line, assign_marks(marks_student, $1, $3));
    }
;

result_statement:
    RESULT INTEGER ';' {
        report_semantic_error(@2.first_line, display_result($2));
    }
;

%%

void yyerror(const char *message)
{
    fprintf(stderr, "Line %d: %s\n", yylloc.first_line, message);
    had_error = 1;
}

