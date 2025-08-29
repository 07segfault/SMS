#include "../includes/sms.h"
#include "stdio.h"
#include "stdlib.h"

const char *filename = "students.dat";

enum {
  ADD_STUDENT = 1,
  LIST_STUDENTS,
  SEARCH_BY_ID,
  DELETE_BY_ID,
  SAVE_DATA,
  EXIT
};

int main() {
  bool running = true;

  StudentList list;
  init_list(&list);
  load_from_file(&list, filename);

  while (running) {
    print_menu();
    int choice = read_int_from_stdin("Enter an option: ");

    switch (choice) {
    case ADD_STUDENT: {
      char name[100];
      int age;
      float gpa;

      printf("Enter student's name: ");
      read_line_from_stdin(name, sizeof(name));
      age = read_int_from_stdin("Enter student's age: ");
      gpa = read_float_from_stdin("Enter student's gpa: ");
      add_student(&list, name, age, gpa);
      break;
    }

    case LIST_STUDENTS:
      list_students(&list);
      break;

    case SEARCH_BY_ID: {
      int search_id =
          read_int_from_stdin("Enter the ID of the student you want to find: ");
      Student *s = find_student_by_id(&list, search_id);
      if (s) {
        student_print(s);
      }
      break;
    }

    case DELETE_BY_ID: {
      int delete_id = read_int_from_stdin(
          "Enter the ID of the student you want to delete: ");
      if (delete_student_by_id(&list, delete_id)) {
        printf("Student with id = %d is deleted successfully!\n\n", delete_id);
      };
      break;
    }

    case SAVE_DATA:
      if (save_to_file(&list, filename)) {
        printf("Your list is saved successfully!");
      };
      break;

    case EXIT:
      if (save_to_file(&list, filename)) {
        printf("Your list is saved successfully!\n\n");
      };
      free_student_list(&list);
      printf("The program ended successfully!\n");
      running = false;
      break;

    default:
      printf("Invalid option. Please try again.\n\n");
      break;
    }
  }

  return EXIT_SUCCESS;
}