%option noyywrap noinput nounput yylineno never-interactive

%{
#include "eduscript.tab.h"

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define YY_USER_ACTION yylloc.first_line = yylineno;
%}

%%

[ \t\r\n]+                 ;
"STUDENT"                  return STUDENT;
"MARKS"                    return MARKS;
"RESULT"                   return RESULT;
"SEMESTER"                 return SEMESTER;
"CGPA"                     return CGPA;
"CREDIT"                   return CREDIT;
"ID"                       return ID;
[=;{}]                     return yytext[0];

[0-9]+\.[0-9]+             {
    yylval.real = strtod(yytext, NULL);
    return REAL;
}

-?[0-9]+                   {
    errno = 0;
    yylval.number = strtol(yytext, NULL, 10);
    if (errno == ERANGE) {
        fprintf(stderr, "Line %d: lexical error: integer out of range\n", yylineno);
        return YYerror;
    }
    return INTEGER;
}

\"[^\"\r\n]*\"             {
    size_t length = (size_t)yyleng - 2;
    if (length >= sizeof yylval.text) {
        fprintf(stderr, "Line %d: lexical error: name too long\n", yylineno);
        return YYerror;
    }
    memcpy(yylval.text, yytext + 1, length);
    yylval.text[length] = '\0';
    return STRING;
}

\"[^\"\r\n]*               {
    fprintf(stderr, "Line %d: lexical error: unterminated string\n", yylineno);
    return YYerror;
}

[A-Za-z_][A-Za-z_0-9]*     {
    if ((size_t)yyleng >= sizeof yylval.text) {
        fprintf(stderr, "Line %d: lexical error: identifier too long\n", yylineno);
        return YYerror;
    }
    memcpy(yylval.text, yytext, (size_t)yyleng + 1);
    return IDENTIFIER;
}

.                          {
    fprintf(stderr, "Line %d: lexical error: invalid character '%s'\n", yylineno, yytext);
    return YYerror;
}

<<EOF>>                    { yylloc.first_line = yylineno; return 0; }

%%

