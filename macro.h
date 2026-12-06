#ifndef MACRO_H
#define MACRO_H

#include "defs_utils.h"

/* Represents a macro definition and its expanded content */
typedef struct
{
    char name_macro[MAX_NAME];
    char *value_macro;
} Macro;

void name_macros(char *file_name, Macro **all_macro, FILE *input_file, int *no_outfile, int *length_array_macro, const char *instruction_words[], const char *guidance_words[], const char *Register[], Label *all_label, int length_array_label);
void print_macros(Macro *all_macro, int length_array_macro);
void replace_macro(Macro *all_macro, int length_array_macro, FILE *input_file, FILE *output_file);
void print_label(Label *all_label, int length_array_label);

int macro_not_label(int current_line, char *file_name, Label *array_name_label, const int index_array_label, char *macro_name);
void label_name(Label **all_label, int *length_array_label, FILE *input_file, const char *instruction_words[], const char *guidance_words[], const char *Register[]);

#endif /* MACRO_H */