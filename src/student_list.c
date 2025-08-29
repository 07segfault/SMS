#include "../includes/student_list.h"
#include <stdio.h>
#include <string.h>

void free_student_list(StudentList *list) { free(list->students); }

bool delete_student_by_id(StudentList *list, int id) {
  for (size_t i = 0; i < list->size; i++) {
    Student *s = &list->students[i];
    if (s->id == id) {
      size_t delete_idx = i;
      for (size_t j = delete_idx; j < list->size; j++) {
        list->students[j] = list->students[j + 1];
      }
      list->size--;
      return true;
    }
  }
  printf("Couldn't find and delete a student whose id = %d\n\n", id);
  return false;
}

Student *find_student_by_id(StudentList *list, int id) {
  for (size_t i = 0; i < list->size; i++) {
    Student *s = &list->students[i];
    if (s->id == id) {
      return s;
    }
  }
  printf("Couldn't find a student whose id = %d\n\n", id);
  return NULL;
}

void init_list(StudentList *list) {
  list->students = NULL;
  list->capacity = 0;
  list->size = 0;
  list->next_id = 1;
}

bool ensure_capacity(StudentList *list) {
  if (list->capacity >= list->size + 1) {
    return true;
  }

  size_t newcap = list->capacity ? list->capacity * 2 : 5;

  Student *tmp = (Student *)realloc(list->students, sizeof(Student) * newcap);

  if (!tmp) {
    perror("realloc");
    return false;
  }

  list->students = tmp;
  list->capacity = newcap;

  return true;
}

void add_student(StudentList *list, const char *null_terminated_name, int age,
                 float gpa) {
  if (!ensure_capacity(list)) {
    fprintf(stderr, "%s\n", "Couldn't add new student!");
    exit(EXIT_FAILURE);
  }

  Student new_student = {.id = list->next_id++, .age = age, .gpa = gpa};
  strncpy(new_student.name, null_terminated_name, NAME_LEN);

  list->students[list->size++] = new_student;

  printf("\nA new student is added successfully!\n\n");
}

void list_students(StudentList *list) {
  if (list->size == 0) {
    printf("No Students exist 📂\n\n");
    return;
  }
  printf("\n%-5s %-20s %-5s %-5s\n", "ID", "Name", "Age", "GPA");
  printf("------------------------------------------\n");
  for (size_t i = 0; i < list->size; ++i) {
    Student *s = &list->students[i];
    printf("%-5d %-20s %-5d %-5.2f\n\n", s->id, s->name, s->age, s->gpa);
  }
}