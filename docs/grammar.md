# EduScript grammar

Keywords are uppercase. IDs and marks are decimal integers with an optional minus sign. Names are double-quoted strings on one line. Subject names are case-sensitive identifiers.

    program             -> statement_list
    statement_list      -> empty | statement_list statement
    statement           -> student_declaration | marks_declaration | result_statement
    student_declaration -> STUDENT STRING ID INTEGER ';'
    marks_declaration   -> marks_header '{' subject_list '}'
    marks_header        -> MARKS INTEGER
    subject_list        -> subject_assignment | subject_list subject_assignment
    subject_assignment  -> IDENTIFIER '=' INTEGER ';'
    result_statement    -> RESULT INTEGER ';'

An empty program is valid. A marks block needs at least one assignment. Each assignment ends with a semicolon, while the block itself ends at the closing brace.

For example, `STUDENT "Rahim" ID 101;` registers a student, `MARKS 101 { CSE = 85; }` adds one subject, and `RESULT 101;` prints the record.

The parser also has a diagnostic rule for an identifier in command position.
For example, it reports `PRINT 101;` as an unknown command.
