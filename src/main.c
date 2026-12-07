#include "eduscript.tab.h"

#include <stdio.h>
#include <string.h>

extern FILE *yyin;
extern int had_error;
int yylex_destroy(void);

int main(int argc, char *argv[])
{
    if (argc == 2 && strcmp(argv[1], "--help") == 0) {
        printf("Usage: %s <file.edu>\n", argv[0]);
        return 0;
    }
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <file.edu>\n", argv[0]);
        return 1;
    }

    yyin = fopen(argv[1], "r");
    if (yyin == NULL) {
        perror(argv[1]);
        return 1;
    }

    int parse_status = yyparse();
    fclose(yyin);
    yylex_destroy();
    return (parse_status != 0 || had_error) ? 1 : 0;
}
