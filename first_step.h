#ifndef FIRST_STEP_H
#define FIRST_STEP_H

#include "defs_utils.h"

#define TRUE 1
#define FALSE 0
#define ERROR_IN 9

void commands_data(FILE *input_file, int *counter_all_data, Label *all_label, int length_array_label, Data **all_data);
int found_entry(int current_line, char *name_file, char *line, Entry **all_entry, int *index_entry, int found_label, Label *all_label, int length_array_label, Extern *all_extern, int index_extern);
int found_extern(int current_line, char *name_file, char *line, Extern **all_extern, int *index_extern, int found_label, Label *all_label, int length_array_label, Entry *all_entry, int index_entry);

int check_data(int current_line, char *name_file, char *line, int found_label, int *count_of_num, int **array_num, int *index_num);
void replace_data(char *name_label_data, Data *all_data, int *index_data, int count_of_num, int *array_num, int index_num, int found_label);
int check_string(int current_line, char *name_file, char *line, int found_label, char *name_label_data, Data *all_data, int *index_data);
void free_entry(Entry *all_entry, const int index_entry);
void free_extern(Extern *all_extern, const int index_extern);

int validateComma(char *inputStr, char *identifier);
int num_operand(char *line);
int instruct(char **array_label_instruct, int *index_label_instruct, char *name_label_data, Label *all_label, int length_array_label, char *name_command, char *line, int *ic, char (*code)[MEMORY_SIZE][16], char *name_file, int line_num, int found_label, Extern *all_extern, int index_extern);
int chek_instruct(char **array_label_instruct, int *index_label_instruct, char *name_label_data, int num_op, char *name_command, char *line, int size, char (*code)[MEMORY_SIZE][16], int *ic, char *name_file, int line_num, Label *all_label, int length_array_label, Extern *all_extern, int index_extern);

int type_check(char *token, int line_num, char *name_file);
char *binNum(int x, int sizeArray);

#endif /* FIRST_STEP_H */