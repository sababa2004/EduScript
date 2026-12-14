# EduScript

EduScript is a small command-line language for registering students, assigning
subject marks, and displaying academic results. The project demonstrates
lexical analysis with Flex, syntax analysis with GNU Bison, and semantic
validation and calculations in C. GCC builds the executable.

## Project structure

| Path | Purpose |
| --- | --- |
| `src/eduscript.l` | Flex token rules and lexical diagnostics |
| `src/eduscript.y` | Bison grammar and calls to the C functions |
| `src/student.h`, `src/student.c` | Fixed-size records, validation, grading, and result display |
| `src/main.c` | Command-line arguments, file input, and exit status |
| `tests/valid/`, `tests/invalid/` | Sample programs and expected outputs |
| `docs/` | Grammar and project walkthrough with viva questions |
| `build/` | Generated C files and executable |
| `Makefile` | Build order and compiler options |

## Language example

```text
STUDENT "Rahim" ID 101;
STUDENT "Karim" ID 102;

MARKS 101 {
    CSE201 = 85 CREDIT 3;
    CSE202 = 90 CREDIT 1.5;
}

RESULT 101;
CGPA 101;
RESULT 102;
```

Rahim's total is 253, his average is 84.33, and his grade is A+ with a
GPA of 4.00. Karim's result says that no marks are available.

## Tokens and grammar

| Category | Examples |
| --- | --- |
| Keywords | `STUDENT`, `MARKS`, `RESULT`, `ID` |
| Identifiers | `CSE`, `MATH_1` |
| String literals | `"Rahim"`, `"Asha Khan"` |
| Integer literals | `101`, `85`, `-1` |
| Assignment operator | `=` |
| Delimiters | `;`, `{`, `}` |

Flex skips whitespace and counts line breaks. The grammar starts with a
program containing a statement list. Each statement is a student declaration,
a marks declaration, or a result request. A marks declaration consists of a
student ID and a braced list of one or more subject assignments.
See [the full grammar](docs/grammar.md).

## Semantic rules and grading

- Register each student ID once. Register a student before using their ID in
  `MARKS` or `RESULT`.
- Marks must be integers from 0 through 100. Each subject can occur only once
  per student, even across separate marks blocks. Subject names are case-sensitive.
- Add all accepted subject marks to get the total. Divide that total by the
  number of subjects to get the average. Each subject has equal weight.
- Use the unrounded average for the BUBT letter grade and grade point scale.
- Use credit-weighted SGPA for one semester and credit-weighted CGPA across all stored semesters.
  Display the average and GPA to two decimal places.

| Average | Grade | GPA |
| --- | --- | --- |
| 80 to 100 | A+ | 4.00 |
| 75 to below 80 | A | 3.75 |
| 70 to below 75 | A- | 3.50 |
| 65 to below 70 | B+ | 3.25 |
| 60 to below 65 | B | 3.00 |
| 55 to below 60 | B- | 2.75 |
| 50 to below 55 | C+ | 2.50 |
| 45 to below 50 | C | 2.25 |
| 40 to below 45 | D | 2.00 |
| Below 40 | F | 0.00 |

This scale follows BUBT's published [Evaluation & Grading System](https://www.bubt.edu.bd/page/evaluation-grading-system). BUBT theory courses commonly use 3.00 credits and laboratory courses commonly use 1.50 credits. EduScript accepts an explicit `CREDIT` value for each subject.

## Build and run

Use Flex, GNU Bison 3.8 or newer, GCC with C11 support, and GNU Make 4.3 or
newer. Run the commands from the `EduScript` directory in a Linux, WSL,
or MSYS2 shell with those tools on your PATH.

```sh
make
./build/eduscript tests/valid/test4.edu
./build/eduscript --help
make test
```

On Windows with native GCC, the executable is `build/eduscript.exe`. From
PowerShell, run it as `./build/eduscript.exe tests/valid/test4.edu`.

Make generates the Bison parser and token header first. It then runs Flex and
compiles the generated C together with `student.c` and `main.c`. The lexer
uses Flex's `noyywrap` option, so the link needs only the standard C library.

A successful run returns exit code 0. Invalid input, a missing argument, or a
file-open error returns 1. Normal results go to standard output, and diagnostics
go to standard error.

## Tests

The numbered `.edu` inputs have matching `.expected.txt` files. For valid
cases, compare standard output and check for exit code 0. For invalid cases,
compare standard error and check for exit code 1. An invalid file may also
print registrations or results from statements already processed.

| Directory | Cases in test number order |
| --- | --- |
| `tests/valid/` | 1. Registration. 2. Multiple registrations and a result with no marks. 3. Marks at 0 and 100. 4. Multi-subject result and GPA. 5. Results for two students and separate marks blocks. |
| `tests/invalid/` | 1. Missing semicolon. 2. Missing ID value. 3. Marks above 100. 4. Duplicate ID. 5. Unknown result ID. 6. Unknown marks ID. 7. Duplicate subject. 8. Negative marks. 9. Unknown command. 10. Invalid character. |

The complete suite can be run with `make test`. It builds the executable if
needed, runs every file in `tests/valid/` and `tests/invalid/`, checks the
expected output and exit status, and prints a pass/fail summary.

To compare one valid and one invalid case manually, use `diff` on the captured output.

```sh
./build/eduscript tests/valid/test4.edu > build/test.out
diff -u --strip-trailing-cr tests/valid/test4.expected.txt build/test.out

./build/eduscript tests/invalid/test7.edu 2> build/test.err
echo "$?"
diff -u --strip-trailing-cr tests/invalid/test7.expected.txt build/test.err
```

## Limitations

Records live only for the current process. A source file can register up to
100 students and assign up to 20 subjects per student. Names and identifiers
are limited to 63 bytes. Names occupy a single quoted line and support no
escape sequences. IDs fit in C's signed `long`.

Statements run as they are parsed. A semantic error rejects the individual
registration or assignment and processing continues. Earlier accepted work
stays in memory. A syntax or lexical error stops parsing.

See [the project walkthrough and viva questions](docs/project_explanation.md).
