#ifndef IO_UTILS_H
#define IO_UTILS_H

#include <stdlib.h>

void strip_newline(char *s);
char *read_line_from_stdin(char *buf, size_t bufsize);
float read_float_from_stdin(const char *prompt);
int read_int_from_stdin(const char *prompt);

#endif