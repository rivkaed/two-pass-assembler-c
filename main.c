#include "macro.h"
#include "first_step.h"
#include "second_step.h"

#define SAFE_FILE_NAME 256

int main(int argc, char *argv[])
{
    int index_argv = 1;
    FILE *output_file;
    FILE *input_file;
    int i;

    int length_array_macro;
    char name_file[SAFE_FILE_NAME];

    /* Supported assembly instructions */
    const char *instruction_words[] = {
        "mov", "cmp", "add", "sub", "lea", "clr", "not", "inc",
        "dec", "jmp", "bne", "red", "prn", "jsr", "rts", "stop"};

    /* Supported assembler directives */
    const char *guidance_words[] = {
        ".data", ".string", ".entry", ".extern"};

    /* Supported CPU registers */
    const char *Register[] = {
        "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "PSW"};

    Label *all_label;
    int length_array_label;

    Macro *all_macro = NULL;
    int no_outfile = 0;

    int counter_all_data = 0;
    Data *all_data = NULL;
    char line[MAX_LINE_LENGTH];
    char *token;

    Entry *all_entry = NULL;
    Extern *all_extern = NULL;

    int index = 0;
    int found_label = 0;

    int index_entry = 0;
    int index_extern = 0;
    int index_data = 0;
    int index_code = 0;
    int index_label_instruct = 0;

    int index_num = 0;
    int current_line = 0;
    int correct = 0;
    char name_label_data[MAX_LABEL_LENGTH];

    int *array_num = NULL;
    int count_of_num = 0;

    int ic = 100; /* Instruction Counter starts at memory address 100 */
    int PC = 0;

    char code[3996][16];
    char *array_label_instruct;

    char *copy_line;
    char init_string[16] = "000000000000000";
    char file[5];

    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <file1.as> [file2.as ...]\n", argv[0]);
        return 1;
    }

    while (argc > 1)
    {
        i = 0;
        PC = 0;
        all_macro = NULL;
        all_label = NULL;
        all_entry = NULL;
        all_extern = NULL;
        all_data = NULL;
        array_num = NULL;
        length_array_macro = 0;
        length_array_label = 0;

        counter_all_data = 0;
        count_of_num = 0;
        current_line = 0;

        index_entry = 0;
        index_extern = 0;
        index_data = 0;
        no_outfile = 0;

        while (ic <= 3996)
        {
            strcpy(code[index], init_string);
            ic++;
        }
        ic = 100;

        input_file = fopen(argv[index_argv], "r");
        if (input_file == NULL)
        {
            fprintf(stderr, "Error: Could not open input file %s\n", argv[index_argv]);
            exit(EXIT_FAILURE);
        }

        strncpy(name_file, argv[index_argv], SAFE_FILE_NAME - 1);
        name_file[SAFE_FILE_NAME - 1] = '\0';

        /* Pre-assembler stage: Macro expansion */
        label_name(&all_label, &length_array_label, input_file, instruction_words, guidance_words, Register);
        fseek(input_file, 0, SEEK_SET);
        name_macros(name_file, &all_macro, input_file, &no_outfile, &length_array_macro, instruction_words, guidance_words, Register, all_label, length_array_label);

        if (no_outfile == 0)
        {
            while (name_file[i] != '\0')
                i++;
            name_file[i - 1] = 'm'; /* Change extension from .as to .am */

            output_file = fopen(name_file, "w");
            fseek(input_file, 0, SEEK_SET);
            replace_macro(all_macro, length_array_macro, input_file, output_file);
            fclose(output_file);
        }

        /* First Pass: Symbol table construction and syntax validation */
        counter_all_data = 0;
        if (no_outfile == 0)
        {
            fclose(input_file);
            input_file = fopen(name_file, "r");
        }
        else
        {
            fseek(input_file, 0, SEEK_SET);
        }

        commands_data(input_file, &counter_all_data, all_label, length_array_label, &all_data);
        if (counter_all_data > 0)
            all_data = (Data *)malloc(counter_all_data * sizeof(Data));
        fseek(input_file, 0, SEEK_SET);

        current_line = 0;
        while (fgets(line, sizeof(line), input_file))
        {
            copy_line = strdup(line);
            found_label = 0;
            current_line++;

            token = strtok(copy_line, " :\t\n");
            if (token == NULL)
            {
                free(copy_line);
                continue;
            }
            if (strcmp(token, ".entry") == 0)
            {
                correct = found_entry(current_line, name_file, line, &all_entry, &index_entry, found_label, all_label, length_array_label, all_extern, index_extern);
            }
            else if (strcmp(token, ".extern") == 0)
            {
                correct = found_extern(current_line, name_file, line, &all_extern, &index_extern, found_label, all_label, length_array_label, all_entry, index_entry);
            }
            free(copy_line);
            copy_line = NULL;
        }

        if (correct == 0)
        {
            no_outfile = 1;
            free_label(all_label, length_array_label);
            free_entry(all_entry, index_entry);
            free_extern(all_extern, index_extern);
            fclose(input_file);
            argc--;
            index_argv++;
            continue;
        }

        fseek(input_file, 0, SEEK_SET);
        current_line = 0;
        while (fgets(line, sizeof(line), input_file))
        {
            copy_line = strdup(line);
            index = 0;
            found_label = 0;
            count_of_num = 0;
            index_num = 0;
            current_line++;

            if ((strlen(line) == 0) || (line[0] == ';'))
            {
                free(copy_line);
                continue;
            }
            token = strtok(copy_line, " :\t\n");
            if (token == NULL)
            {
                free(copy_line);
                copy_line = NULL;
                continue;
            }
            if (strcmp(token, "macr") == 0 || strcmp(token, "endmacr") == 0 || strcmp(token, ".entry") == 0 || strcmp(token, ".extern") == 0)
            {
                free(copy_line);
                copy_line = NULL;
                continue;
            }

            while (index < length_array_label)
            {
                if (strcmp(all_label[index].name_label, token) == 0)
                {
                    strcpy(name_label_data, token);
                    token = strtok(NULL, " \t\n");
                    found_label = 1;
                }
                index++;
            }

            if (found_label == 0)
            {
                token = strtok(copy_line, " \t\n");
            }

            if (strcmp(token, ".data") == 0)
            {
                correct = check_data(current_line, name_file, line, found_label, &count_of_num, &array_num, &index_num);
                if (correct == 1)
                {
                    replace_data(name_label_data, all_data, &index_data, count_of_num, array_num, index_num, found_label);
                }
            }
            else if (strcmp(token, ".string") == 0)
            {
                correct = check_string(current_line, name_file, line, found_label, name_label_data, all_data, &index_data);
                if (correct == 0)
                {
                    free(copy_line);
                    continue;
                }
            }
            else
            {
                for (index = 0; index < 16; index++)
                {
                    if (strcmp(instruction_words[index], token) == 0)
                        correct = instruct(&array_label_instruct, &index_label_instruct, name_label_data, all_label, length_array_label, token, line, &ic, &code, name_file, current_line, found_label, all_extern, index_extern);
                }
            }

            if (correct == 0)
                no_outfile = 1;

            free(copy_line);
            copy_line = NULL;
        }

        /* Second Pass: Address resolution and binary machine code encoding */
        if (no_outfile == 0)
        {
            update_address(all_data, index_data, ic, &PC, all_label, length_array_label, all_entry, index_entry);
            update_address_ins(code, 100 + ic, array_label_instruct, all_label, length_array_label);
            update_address_entry(all_entry, index_entry, all_label, length_array_label);

            index_code = ic;
            replace_data_code(code, &index_code, all_data, index_data);
        }

        fclose(input_file);
        argc--;
        index_argv++;
        if (array_num != NULL)
            free(array_num);

        if (no_outfile == 1)
            continue;

        /* Generate output files (.ob, .ext, .ent) */
        memset(file, '\0', sizeof(file));
        strcpy(file, ".ob");
        change_extension(name_file, file);

        output_file = fopen(name_file, "w");
        create_file_ob(output_file, ic - 100, PC, code, index_code);
        fclose(output_file);

        if (index_extern > 0)
        {
            memset(file, '\0', sizeof(file));
            strcpy(file, ".ext");
            change_extension(name_file, file);
            output_file = fopen(name_file, "w");
            create_file_ext(output_file, index_extern, all_extern);
            fclose(output_file);
        }
        if (index_entry > 0)
        {
            memset(file, '\0', sizeof(file));
            strcpy(file, ".ent");
            change_extension(name_file, file);
            output_file = fopen(name_file, "w");
            create_file_ent(output_file, index_entry, all_entry);
            fclose(output_file);
        }
        free_label(all_label, length_array_label);
        free_entry(all_entry, index_entry);
        free_extern(all_extern, index_extern);
    }
    return 0;
}