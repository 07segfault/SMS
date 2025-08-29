#include "../includes/file_utils.h"

FILE *file_open(const char *filename, const char *mode) {
  FILE *fp = fopen(filename, mode);

  if (!fp) {
    perror("fopen");
    puts("Couldn't Open a file to save your list!");
    puts("");
    return NULL;
  }

  return fp;
}

bool save_to_file(StudentList *list, const char *filename) {
  if (!list->size) {
    puts("Your list doesn't have Students to save!");
    puts("Suggestion: Try adding some info to your list and save again");
    puts("");
    return false;
  }

  FILE *fp = file_open(filename, "wb");
  if (!fp)
    return false;

  bool is_size_written_success =
      fwrite(&list->size, sizeof(list->size), 1, fp) == 1;
  bool is_nextid_written_success =
      fwrite(&list->next_id, sizeof(list->next_id), 1, fp) == 1;
  bool is_students_written_success =
      fwrite(list->students, sizeof(Student), list->size, fp) == list->size;

  if (!is_size_written_success || !is_nextid_written_success ||
      !is_students_written_success) {
    perror("fwrite");
    puts("Couldn't save your list!");
    puts("");
    fclose(fp);
    return false;
  }

  fclose(fp);
  return true;
}

bool load_from_file(StudentList *list, const char *filename) {
  FILE *fp = file_open(filename, "rb");
  if (!fp)
    return false;

  bool is_size_read_success =
      fread(&list->size, sizeof(list->size), 1, fp) == 1;
  bool is_nextid_read_success =
      fread(&list->next_id, sizeof(list->next_id), 1, fp) == 1;

  if (!is_size_read_success || !is_nextid_read_success) {
    perror("fwrite");
    puts("The loaded file is empty!");
    puts("Suggestion: Try adding some students to you list!");
    puts("");
    fclose(fp);
    return false;
  }

  if (list->size == 0) {
    puts("The file contains an empty student list!");
    puts("Suggestion: Try adding some info to your list and save again");
    puts("");
    fclose(fp);
    return false;
  }

  if (!ensure_capacity(list)) {
    puts("Couldn't load data although data is read successfully!");
    puts("Supposition: Maybe you have a potato PC!");
    puts("");
    fclose(fp);
    return false;
  }

  bool is_students_written_success =
      fread(list->students, sizeof(Student), list->size, fp) == list->size;

  if (!is_students_written_success) {
    perror("fread");
    puts("Couldn't read the student info from the list in the file");
    puts("Supposition: Maybe the file has corrupted data!");
    puts("");
    fclose(fp);
  }

  return true;
}
