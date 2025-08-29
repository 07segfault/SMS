#include "../includes/io_utils.h"
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

float read_float_from_stdin(const char *prompt) {
  char buf[100];
  char *end;

  while (true) {
    if (prompt) {
      printf("%s", prompt);
    }
    read_line_from_stdin(buf, sizeof(buf));

    if (*buf != '\0') {
      float input = strtof(buf, &end);

      if (end != buf) {
        return input;
      }
    }
  }
}

void strip_newline(char *s) {
  size_t str_len = strlen(s);
  if (str_len > 0 && s[str_len - 1] == '\n') {
    s[str_len - 1] = '\0';
  }
}

char *read_line_from_stdin(char *buf, size_t bufsize) {
  if (!fgets(buf, bufsize, stdin)) {
    buf[0] = '\0';
    return buf;
  }

  strip_newline(buf);
  return buf;
}

int read_int_from_stdin(const char *prompt) {
  char buf[100];
  char *end;

  while (true) {
    if (prompt) {
      printf("%s", prompt);
    }
    read_line_from_stdin(buf, sizeof(buf));

    if (*buf != '\0') {
      int input = (int)strtol(buf, &end, 10);

      if (end != buf) {
        return input;
      }
    }
  }
}