#ifndef STUDENT_H
#define STUDENT_H

#define NAME_LEN 100

typedef struct {
  int id;
  char name[NAME_LEN];
  int age;
  float gpa;
} Student;

void student_print(Student *s);

#endif