#include "../includes/student.h"
#include <stdio.h>

void student_print(Student *s) {
  printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
  printf("------------------------------------------\n");
  printf("%-5d %-20s %-5d %-5.2f\n\n", s->id, s->name, s->age, s->gpa);
}