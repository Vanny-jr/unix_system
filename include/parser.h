#ifndef PARSER_H // Prevents the compiler adding this more than once
#define PARSER_H // Marks the header file defined so subsequent includes are skipped

int parse_line(char *line, char**args, int max_args);

#endif // Close the #ifndef