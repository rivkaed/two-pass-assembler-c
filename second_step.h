#ifndef SECOND_STEP_H
#define SECOND_STEP_H

#include "defs_utils.h"

void update_address(Data *all_data, int index_data, int IC, int *PC, Label *all_label, int length_array_label, Entry *all_entry, int index_entry);
void replace_data_code(char code[MEMORY_SIZE][16], int *index_code, Data *all_data, int index_data);
void update_address_ins(char code[MEMORY_SIZE][16], int ic, char *array_label_instruct, Label *all_label, int length_array_label);
void update_address_entry(Entry *all_entry, int index_entry, Label *all_label, int length_array_label);
void change_extension(char *filename, char *file);
void create_file_ob(FILE *output_file, int ic, int PC, char code[MEMORY_SIZE][16], int index_code);
void create_file_ext(FILE *output_file, int index_extern, Extern *all_extern);
void create_file_ent(FILE *output_file, int index_entry, Entry *all_entry);

#endif /* SECOND_STEP_H */