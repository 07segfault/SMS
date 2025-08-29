#ifndef STUDENT_LIST_H
#define STUDENT_LIST_H

#include "student.h"
#include <stdbool.h>
#include <stdlib.h>

typedef struct {
  Student *students;
  size_t size;
  size_t capacity;
  int next_id;
} StudentList;

Student *find_student_by_id(StudentList *list, int id);
void add_student(StudentList *list, const char *name, int age, float gpa);
void init_list(StudentList *list);
void list_students(StudentList *list);
bool delete_student_by_id(StudentList *list, int id);
bool ensure_capacity(StudentList *list);
void free_student_list(StudentList *list);

#endif