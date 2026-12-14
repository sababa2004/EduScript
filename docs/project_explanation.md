# How EduScript works

## From source file to result

1. **File input.** `main.c` opens the requested `.edu` file, gives its file
   handle to Flex as `yyin`, and calls Bison's `yyparse()`.
2. **Lexical analysis.** The Flex scanner reads characters and returns tokens.
   For `CSE = 85;`, it returns the identifier `CSE`, the literal `=`, the
   integer `85`, and the literal `;`. It passes values through `yylval`
   and keeps the source line in `yylloc`.
3. **Syntax analysis.** Bison checks whether the tokens match the grammar.
   `IDENTIFIER '=' INTEGER ';'` is one complete subject assignment.
   A missing semicolon means the token sequence cannot match that rule.
4. **Semantic analysis.** When a rule matches, its action calls a C function.
   For example, the parser finds the student when it enters a marks block and
   passes that student to `assign_marks()` for each complete assignment.
   C checks the marks range, duplicate subjects, and array capacity.
5. **Result processing.** `display_result()` reads the student's subject array,
   sums the marks, calculates the average, and calls `calculate_grade()`.
   `main.c` uses the parse result and error flag to choose the exit status.

The grammar can accept `CSE = 101;` because the statement has the right token
sequence. The semantic check rejects it because the marks are outside 0 to 100.

## Student storage

A single array holds student records. Each record has a name, an ID, an array
of subject records, and a count of occupied subject slots. `find_student()`
checks stored IDs one by one. The arrays have small fixed limits, so a linear
search is easy to trace and explain.

## Viva questions and answers

1. **What does Flex do?** It turns source characters into tokens and reports
   unrecognized characters, invalid strings, and integers outside the range
   the C type can hold.
2. **What does Bison do?** It checks token order against the grammar and
   runs the C actions attached to matching rules.
3. **What is a semantic value?** It is the data carried by a token. An
   integer token carries a `long`, and a string or identifier carries text.
4. **Why is `CSE = 101;` a semantic error?** The assignment follows the
   grammar. Its integer value violates the valid marks range.
5. **How do you detect a duplicate subject?** Walk the selected student's
   subject array and compare each stored name with the incoming name.
6. **Why cast the total to `double`?** It makes the division keep the
   fractional part. For example, 253 divided by 3 displays as 84.33.
7. **How do SGPA and CGPA work?** EduScript calculates grade points from BUBT's
   table, multiplies each point by the course credit, and divides by total
   credits. SGPA covers one semester. CGPA combines all stored semesters.
8. **Where do line numbers come from?** Flex counts source newlines, and
   Bison reads those locations when reporting errors or running actions.
9. **Why generate Bison output first?** Flex includes the generated Bison
   header to share token definitions and semantic value types.
10. **Does EduScript create machine code from `.edu` files?** The executable
    interprets statements directly through parser actions. GCC translates
    the implementation's C code into the executable.
