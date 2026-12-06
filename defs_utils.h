#ifndef DEFS_UTILS_H
#define DEFS_UTILS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_NAME 32
#define MAX_NAME_FILE 256
#define MAX_LINE_LENGTH 81
#define MAX_LABEL_LENGTH 32
#define MEMORY_SIZE 3996

/* Represents a symbol table label */
typedef struct
{
    char *name_label;
    int address_label;
} Label;

/* Represents an entry in the data image table */
typedef struct
{
    int *number_data;
    char *name_label;
    int size;
    char *string;
} Data;

/* Represents an external symbol and all memory addresses referencing it */
typedef struct
{
    char *name_label;
    int *address_label;
    int size;
} Extern;

/* Represents an entry symbol exported by the current file */
typedef struct
{
    char *name_label;
    int address_label;
} Entry;

/* Defines an assembly instruction and its valid addressing modes */
typedef struct
{
    char *name;
    char *opcode;
    int num_operands;
    int valid_source_modes[4];
    int valid_dest_modes[4];
} Command;

int is_label(char *name_label, const char *instruction_words[], const char *guidance_words[], const char *Register[]);
char *strdup(const char *s);
void free_label(Label *array_name_label, const int index_array_label);
void update_address_extern(Extern *all_extern, int index_extern, int ic, char *name_of_label);

#endif /* DEFS_UTILS_H */