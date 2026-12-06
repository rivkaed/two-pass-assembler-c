#include "second_step.h"

/* Converts an integer (including negative numbers via two's complement) into a 15-bit binary string */
static void convert_to_binary(int num, char code[MEMORY_SIZE][16], int index_code)
{
    int index = 14;

    if (num < 0)
    {
        num = (~(-num)) + 1 + (1 << 15);
    }

    while (index >= 0)
    {
        code[index_code][index] = (num % 2) + '0';
        num /= 2;
        index--;
    }
    code[index_code][15] = '\0';
}

/* Updates final memory addresses for data symbols */
void update_address(Data *all_data, int index_data, int IC, int *PC, Label *all_label, int length_array_label, Entry *all_entry, int index_entry)
{
    int index = 0;
    int temp = 0;
    if (length_array_label == 0)
        return;

    while (index < index_data)
    {
        temp = 0;
        if (strcmp(all_label[temp].name_label, "no") != 0)
        {
            while (temp < length_array_label)
            {
                if (strcmp(all_label[temp].name_label, all_data[index].name_label) == 0)
                {
                    all_label[temp].address_label = IC + *PC;
                }
                temp++;
            }
        }
        *PC = *PC + all_data[index].size;
        index++;
    }
}

/* Appends encoded data and string values to the end of the machine code image */
void replace_data_code(char code[MEMORY_SIZE][16], int *index_code, Data *all_data, int index_data)
{
    int index = 0;
    int amount = 0;
    while (index < index_data)
    {
        amount = 0;
        while (amount < all_data[index].size)
        {
            if (all_data[index].number_data != NULL)
            {
                convert_to_binary(all_data[index].number_data[amount], code, *index_code);
            }
            else
            {
                convert_to_binary((int)all_data[index].string[amount], code, *index_code);
            }
            (*index_code)++;
            amount++;
        }
        index++;
    }
}

/* Resolves label placeholder words ('???????????????') with actual memory addresses */
void update_address_ins(char code[MEMORY_SIZE][16], int ic, char *array_label_instruct, Label *all_label, int length_array_label)
{
    int index = 100;
    int temp = 0;
    char *start = array_label_instruct;
    char *end;
    int length;
    char label[MAX_LABEL_LENGTH];
    int num = 0;

    while (index <= ic)
    {
        if (strcmp(code[index], "???????????????") == 0)
        {
            memset(label, '\0', sizeof(label));
            temp = 0;
            num = 1;
            end = strchr(start, '\n');
            length = end - start;
            strncpy(label, start, length);

            while (temp < length_array_label)
            {
                if (strcmp(label, all_label[temp].name_label) == 0)
                {
                    num = all_label[temp].address_label;
                    convert_to_binary(num, code, index);
                }
                temp++;
            }
            if (num == 1)
            {
                convert_to_binary(num, code, index);
            }
            start = end + 1;
        }
        index++;
    }
}

/* Records all memory addresses where an external symbol is referenced */
void update_address_extern(Extern *all_extern, int index_extern, int ic, char *name_of_label)
{
    int index = 0;
    int index_array = 0;

    while (index < index_extern)
    {
        if (strcmp(all_extern[index].name_label, name_of_label) == 0)
        {
            index_array = all_extern[index].size;
            (all_extern[index].size)++;

            if (all_extern[index].address_label == NULL)
            {
                all_extern[index].address_label = (int *)calloc(all_extern[index].size, sizeof(int));
            }
            else
            {
                all_extern[index].address_label = (int *)realloc(all_extern[index].address_label, (all_extern[index].size) * sizeof(int));
            }

            if (all_extern[index].address_label == NULL)
            {
                fprintf(stderr, "Error: Memory allocation failed for extern address list\n");
                return;
            }
            all_extern[index].address_label[index_array] = ic;
        }
        index++;
    }
}

void update_address_entry(Entry *all_entry, int index_entry, Label *all_label, int length_array_label)
{
    int index = 0;
    int temp = 0;
    while (index < index_entry)
    {
        temp = 0;
        while (temp < length_array_label)
        {
            if (strcmp(all_entry[index].name_label, all_label[temp].name_label) == 0)
            {
                all_entry[index].address_label = all_label[temp].address_label;
            }
            temp++;
        }
        index++;
    }
}

void change_extension(char *filename, char *file)
{
    char *dot = strrchr(filename, '.');
    if (dot != NULL)
    {
        strcpy(dot, file);
    }
}

/* Writes the object file (.ob) containing instruction and data counts followed by binary words */
void create_file_ob(FILE *output_file, int ic, int PC, char code[MEMORY_SIZE][16], int index_code)
{
    int index = 100;
    fprintf(output_file, "    %d   %d\n", ic, PC);
    while (index < index_code)
    {
        fprintf(output_file, "%04d     %s\n", index, code[index]);
        index++;
    }
}

/* Writes the externals file (.ext) */
void create_file_ext(FILE *output_file, int index_extern, Extern *all_extern)
{
    int index = 0;
    int temp = 0;
    while (index < index_extern)
    {
        temp = 0;
        while (temp < all_extern[index].size)
        {
            fprintf(output_file, "%s     %04d\n", all_extern[index].name_label, all_extern[index].address_label[temp]);
            temp++;
        }
        index++;
    }
}

/* Writes the entries file (.ent) */
void create_file_ent(FILE *output_file, int index_entry, Entry *all_entry)
{
    int index = 0;
    while (index < index_entry)
    {
        fprintf(output_file, "%s     %04d\n", all_entry[index].name_label, all_entry[index].address_label);
        index++;
    }
}