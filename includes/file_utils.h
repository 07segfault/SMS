#ifndef FILE_UTILS_H
#define FILE_UTILS_H

#include "student_list.h"
#include <stdbool.h>
#include <stdio.h>

bool save_to_file(StudentList *list, const char *filename);
bool load_from_file(StudentList *list, const char *filename);
FILE *file_open(const char *filename, const char *mode);

#endif