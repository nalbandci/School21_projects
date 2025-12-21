#ifndef S21_GREP_H
#define S21_GREP_H

#define _GNU_SOURCE              // Для getopt в Linux
#define _POSIX_C_SOURCE 200809L  // Для POSIX функций

#include <ctype.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PATTERNS 100
#define MAX_LINE_LENGTH 1024

typedef struct {
  int e;  // -e pattern
  int i;  // -i ignore case
  int v;  // -v invert match
  int c;  // -c count only
  int l;  // -l list files
  int n;  // -n line numbers
  int h;  // -h no filename
  int s;  // -s suppress errors
  int f;  // -f file patterns
  int o;  // -o only matching
} grep_flags_t;

void parse_arguments(int argc, char *argv[], grep_flags_t *flags,
                     char patterns[][MAX_LINE_LENGTH], int *pattern_count,
                     char *files[], int *file_count);
void process_files(grep_flags_t *flags, char patterns[][MAX_LINE_LENGTH],
                   int pattern_count, char *files[], int file_count);
void read_patterns_from_file(const char *filename,
                             char patterns[][MAX_LINE_LENGTH],
                             int *pattern_count, int suppress_errors);

#endif