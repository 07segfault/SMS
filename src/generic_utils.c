#include "../includes/generic_utils.h"
#include "../includes/student_list.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

void print_menu() {
  puts("=== Student Management System ===");
  puts("1. Add Student");
  puts("2. List Students");
  puts("3. Search by ID");
  puts("4. Delete Student");
  puts("5. Save Data");
  puts("6. Exit");
  puts("-------------------------------");
  puts("");
}
