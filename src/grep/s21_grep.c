#include "s21_grep.h"

int main(int argc, char *argv[]) {
  grep_flags_t flags = {0};
  char patterns[MAX_PATTERNS][MAX_LINE_LENGTH];
  int pattern_count = 0;
  char *files[MAX_PATTERNS];
  int file_count = 0;

  parse_arguments(argc, argv, &flags, patterns, &pattern_count, files,
                  &file_count);
  process_files(&flags, patterns, pattern_count, files, file_count);

  return 0;
}

void parse_arguments(int argc, char *argv[], grep_flags_t *flags,
                     char patterns[][MAX_LINE_LENGTH], int *pattern_count,
                     char *files[], int *file_count) {
  int opt;

  // Если нет аргументов, выводим справку
  if (argc < 2) {
    fprintf(stderr, "Usage: s21_grep [OPTION]... PATTERN [FILE]...\n");
    fprintf(stderr, "Try 's21_grep --help' for more information.\n");
    exit(1);
  }

  while ((opt = getopt(argc, argv, "e:ivclnhsf:o")) != -1) {
    switch (opt) {
      case 'e':
        flags->e = 1;
        strncpy(patterns[(*pattern_count)++], optarg, MAX_LINE_LENGTH - 1);
        patterns[*pattern_count - 1][MAX_LINE_LENGTH - 1] = '\0';
        break;
      case 'i':
        flags->i = 1;
        break;
      case 'v':
        flags->v = 1;
        break;
      case 'c':
        flags->c = 1;
        break;
      case 'l':
        flags->l = 1;
        break;
      case 'n':
        flags->n = 1;
        break;
      case 'h':
        flags->h = 1;
        break;
      case 's':
        flags->s = 1;
        break;
      case 'f':
        flags->f = 1;
        read_patterns_from_file(optarg, patterns, pattern_count, flags->s);
        break;
      case 'o':
        flags->o = 1;
        break;
      default:
        fprintf(stderr, "Usage: s21_grep [-eivclnhsfo] pattern [file...]\n");
        exit(1);
    }
  }

  // Если паттерн не задан через -e или -f, берем первый не-флаг аргумент
  if (*pattern_count == 0 && optind < argc) {
    strncpy(patterns[(*pattern_count)++], argv[optind], MAX_LINE_LENGTH - 1);
    patterns[*pattern_count - 1][MAX_LINE_LENGTH - 1] = '\0';
    optind++;
  }

  // Остальные аргументы - файлы
  for (int i = optind; i < argc; i++) {
    if (*file_count < MAX_PATTERNS) {
      files[*file_count] = argv[i];
      (*file_count)++;
    }
  }
}

void read_patterns_from_file(const char *filename,
                             char patterns[][MAX_LINE_LENGTH],
                             int *pattern_count, int suppress_errors) {
  FILE *file = fopen(filename, "r");
  if (file == NULL) {
    if (!suppress_errors) {
      fprintf(stderr, "s21_grep: %s: No such file or directory\n", filename);
    }
    return;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, sizeof(line), file) != NULL) {
    // Убираем перевод строки
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }

    if (strlen(line) > 0 && *pattern_count < MAX_PATTERNS) {
      strncpy(patterns[*pattern_count], line, MAX_LINE_LENGTH - 1);
      patterns[*pattern_count][MAX_LINE_LENGTH - 1] = '\0';
      (*pattern_count)++;
    }
  }

  fclose(file);
}

void process_files(grep_flags_t *flags, char patterns[][MAX_LINE_LENGTH],
                   int pattern_count, char *files[], int file_count) {
  regex_t regex;
  int regex_flags = REG_EXTENDED;

  if (flags->i) {
    regex_flags |= REG_ICASE;
  }

  // Собираем все паттерны в один
  char combined_pattern[MAX_LINE_LENGTH * MAX_PATTERNS] = "";
  for (int i = 0; i < pattern_count; i++) {
    if (i > 0) {
      strcat(combined_pattern, "|");
    }
    strcat(combined_pattern, "(");
    strcat(combined_pattern, patterns[i]);
    strcat(combined_pattern, ")");
  }

  if (regcomp(&regex, combined_pattern, regex_flags) != 0) {
    fprintf(stderr, "Invalid regular expression\n");
    exit(1);
  }

  // Обрабатываем файлы
  if (file_count == 0) {
    // Чтение из stdin
    char line[MAX_LINE_LENGTH];
    int line_number = 1;
    int match_count = 0;

    while (fgets(line, sizeof(line), stdin) != NULL) {
      int match = regexec(&regex, line, 0, NULL, 0) == 0;

      if (flags->v) {
        match = !match;
      }

      if (match) {
        match_count++;

        if (!flags->c && !flags->l) {
          if (flags->n) {
            printf("%d:", line_number);
          }
          printf("%s", line);
          if (strlen(line) > 0 && line[strlen(line) - 1] != '\n') {
            printf("\n");
          }
        }
      }
      line_number++;
    }

    if (flags->c) {
      printf("%d\n", match_count);
    }
  } else {
    // Обработка каждого файла
    for (int i = 0; i < file_count; i++) {
      FILE *file = fopen(files[i], "r");
      if (file == NULL) {
        if (!flags->s) {
          fprintf(stderr, "s21_grep: %s: No such file or directory\n",
                  files[i]);
        }
        continue;
      }

      char line[MAX_LINE_LENGTH];
      int line_number = 1;
      int match_count = 0;

      while (fgets(line, sizeof(line), file) != NULL) {
        int match = regexec(&regex, line, 0, NULL, 0) == 0;

        if (flags->v) {
          match = !match;
        }

        if (match) {
          match_count++;

          if (flags->l) {
            printf("%s\n", files[i]);
            break;
          }

          if (!flags->c && !flags->o) {
            if (file_count > 1 && !flags->h) {
              printf("%s:", files[i]);
            }

            if (flags->n) {
              printf("%d:", line_number);
            }

            printf("%s", line);
            if (strlen(line) > 0 && line[strlen(line) - 1] != '\n') {
              printf("\n");
            }
          } else if (!flags->c && flags->o && !flags->v) {
            // Обработка флага -o
            const char *ptr = line;
            regmatch_t match;
            int printed_filename = 0;

            while (regexec(&regex, ptr, 1, &match, 0) == 0) {
              if (!printed_filename) {
                if (file_count > 1 && !flags->h) {
                  printf("%s:", files[i]);
                }
                if (flags->n) {
                  printf("%d:", line_number);
                }
                printed_filename = 1;
              }

              for (int j = match.rm_so; j < match.rm_eo; j++) {
                printf("%c", ptr[j]);
              }
              printf("\n");

              ptr += match.rm_eo;
            }
          }
        }
        line_number++;
      }

      if (flags->c && !flags->l) {
        if (file_count > 1 && !flags->h) {
          printf("%s:", files[i]);
        }
        printf("%d\n", match_count);
      }

      fclose(file);
    }
  }

  regfree(&regex);
}