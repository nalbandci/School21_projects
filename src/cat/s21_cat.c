#include "s21_cat.h"

int main(int argc, char *argv[]) {
  cat_flags_t flags = {0};
  char *files[100];
  int file_count = 0;

  parse_arguments(argc, argv, &flags, files, &file_count);
  process_files(&flags, files, file_count);

  return 0;
}

void parse_arguments(int argc, char *argv[], cat_flags_t *flags, char *files[],
                     int *file_count) {
  int opt;
  int option_index = 0;

  static struct option long_options[] = {
      {"number-nonblank", no_argument, 0, 'b'},
      {"number", no_argument, 0, 'n'},
      {"squeeze-blank", no_argument, 0, 's'},
      {0, 0, 0, 0}};

  while ((opt = getopt_long(argc, argv, "beEnstTv", long_options,
                            &option_index)) != -1) {
    switch (opt) {
      case 'b':
        flags->number_nonblank = 1;
        break;
      case 'e':
        flags->show_ends = 1;
        flags->show_nonprinting = 1;
        break;
      case 'E':
        flags->show_ends_only = 1;
        break;
      case 'n':
        flags->number = 1;
        break;
      case 's':
        flags->squeeze_blank = 1;
        break;
      case 't':
        flags->show_tabs = 1;
        flags->show_nonprinting = 1;
        break;
      case 'T':
        flags->show_tabs_only = 1;
        break;
      case 'v':
        flags->show_nonprinting = 1;
        break;
      default:
        fprintf(stderr, "Usage: s21_cat [-benstuv] [file...]\n");
        exit(1);
    }
  }

  for (int i = optind; i < argc; i++) {
    files[*file_count] = argv[i];
    (*file_count)++;
  }
}

void process_files(cat_flags_t *flags, char *files[], int file_count) {
  if (file_count == 0) {
    process_file(stdin, flags);
  } else {
    for (int i = 0; i < file_count; i++) {
      FILE *file = fopen(files[i], "r");
      if (file == NULL) {
        fprintf(stderr, "s21_cat: %s: No such file or directory\n", files[i]);
        continue;
      }
      process_file(file, flags);
      fclose(file);
    }
  }
}

void process_file(FILE *file, cat_flags_t *flags) {
  int line_number = 1;
  int empty_line_count = 0;
  int last_char_was_newline = 1;
  int ch;

  while ((ch = fgetc(file)) != EOF) {
    // Обработка флага -s (сжатие пустых строк)
    if (flags->squeeze_blank) {
      if (ch == '\n') {
        empty_line_count++;
        if (empty_line_count > 1) {
          continue;
        }
      } else {
        empty_line_count = 0;
      }
    }

    // Нумерация строк (в начале строки)
    if (last_char_was_newline) {
      if (flags->number_nonblank) {
        if (ch != '\n') {
          printf("%6d\t", line_number++);
        }
      } else if (flags->number) {
        printf("%6d\t", line_number++);
      }
    }

    // Обработка символа конца строки
    if (ch == '\n') {
      if (flags->show_ends || flags->show_ends_only) {
        printf("$");
      }
      printf("\n");
      last_char_was_newline = 1;
      continue;
    }

    // Обработка табуляции
    if (ch == '\t') {
      if (flags->show_tabs || flags->show_tabs_only) {
        printf("^I");
      } else {
        printf("\t");
      }
      last_char_was_newline = 0;
      continue;
    }

    // Обработка непечатаемых символов
    if (flags->show_nonprinting) {
      if (ch < 32 && ch != 9 && ch != 10) {
        printf("^%c", ch + 64);
      } else if (ch == 127) {
        printf("^?");
      } else if (ch > 127 && ch < 160) {
        printf("M-^%c", ch - 64);
      } else if (ch >= 160 && ch < 255) {
        printf("M-%c", ch - 128);
      } else if (ch == 255) {
        printf("M-^?");
      } else {
        printf("%c", ch);
      }
    } else {
      printf("%c", ch);
    }

    last_char_was_newline = 0;
  }
}