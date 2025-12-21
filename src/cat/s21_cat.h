#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int number_nonblank;   // -b, --number-nonblank
  int show_ends;         // -e (assumes -v)
  int number;            // -n, --number
  int squeeze_blank;     // -s, --squeeze-blank
  int show_tabs;         // -t (assumes -v)
  int show_nonprinting;  // -v
  int show_ends_only;    // -E (GNU, without -v)
  int show_tabs_only;    // -T (GNU, without -v)
} cat_flags_t;

void parse_arguments(int argc, char *argv[], cat_flags_t *flags, char *files[],
                     int *file_count);
void process_files(cat_flags_t *flags, char *files[], int file_count);
void process_file(FILE *file, cat_flags_t *flags);

#endif