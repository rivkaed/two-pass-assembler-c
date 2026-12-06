#include "macro.h"

static void value_macro(int *current_line, char *file_name, Macro *all_macro, int index, FILE *input_file, int *no_outfile)
{
    char line[MAX_LINE_LENGTH];
    int size_value = 0;
    int first_line = 1;
    char *token;

    /* Read macro body until 'endmacr' is encountered */
    while (fgets(line, sizeof(line), input_file))
    {
        (*current_line)++;
        if (strstr(line, "endmacr") != NULL)
        {
            token = strtok(line, " \t\n");
            token = strtok(NULL, " \t\n");
            if (token != NULL)
            {
                fprintf(stderr, "Error in file %s, line %d: Extraneous characters after 'endmacr': %s\n", file_name, *current_line, token);
                *no_outfile = 1;
            }
            return;
        }
        size_value += strlen(line) + 1;

        if (first_line)
        {
            all_macro[index].value_macro = (char *)calloc(size_value, sizeof(char));
            if (all_macro[index].value_macro == NULL)
            {
                fprintf(stderr, "Error: Memory allocation failed for macro content\n");
                fclose(input_file);
                exit(EXIT_FAILURE);
            }
            first_line = 0;
        }
        else
        {
            all_macro[index].value_macro = (char *)realloc(all_macro[index].value_macro, size_value * sizeof(char));
            if (all_macro[index].value_macro == NULL)
            {
                fprintf(stderr, "Error: Memory reallocation failed for macro content\n");
                fclose(input_file);
                exit(EXIT_FAILURE);
            }
        }

        strcat(all_macro[index].value_macro, line);
    }
}

static void check_endmacr(int *current_line, char *file_name, FILE *input_file)
{
    char line[MAX_LINE_LENGTH];
    char *token;
    while (fgets(line, sizeof(line), input_file))
    {
        (*current_line)++;
        if (strstr(line, "endmacr") != NULL)
        {
            token = strtok(line, " \t\n");
            token = strtok(NULL, " \t\n");
            if (token != NULL)
            {
                fprintf(stderr, "Error in file %s, line %d: Extraneous characters after 'endmacr': %s\n", file_name, *current_line, token);
            }
            return;
        }
    }
}

static int check_macro(int current_line, char *file_name, char *macro_name, const char *instruction_words[], const char *guidance_words[], const char *Register[])
{
    int index = 0;
    for (index = 0; index < 16; index++)
    {
        if (strcmp(macro_name, instruction_words[index]) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Macro name cannot match instruction '%s'\n", file_name, current_line, macro_name);
            return 0;
        }
    }
    for (index = 0; index < 4; index++)
    {
        if (strcmp(macro_name, guidance_words[index]) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Macro name cannot match directive '%s'\n", file_name, current_line, macro_name);
            return 0;
        }
    }
    for (index = 0; index < 8; index++)
    {
        if (strcmp(macro_name, Register[index]) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Macro name cannot match register '%s'\n", file_name, current_line, macro_name);
            return 0;
        }
    }
    return 1;
}

static int check_label(char *label_name, const char *instruction_words[], const char *guidance_words[], const char *Register[])
{
    int index = 0;
    for (index = 0; index < 16; index++)
    {
        if (strcmp(label_name, instruction_words[index]) == 0)
            return 0;
    }
    for (index = 0; index < 4; index++)
    {
        if (strcmp(label_name, guidance_words[index]) == 0)
            return 0;
    }
    for (index = 0; index < 8; index++)
    {
        if (strcmp(label_name, Register[index]) == 0)
            return 0;
    }
    return 1;
}

char *strdup(const char *s)
{
    size_t len = strlen(s) + 1;
    char *dup = (char *)malloc(len);
    if (dup)
    {
        strcpy(dup, s);
    }
    return dup;
}

/* Parses and stores all valid macro definitions from the source file */
void name_macros(char *file_name, Macro **all_macro, FILE *input_file, int *no_outfile, int *length_array_macro, const char *instruction_words[], const char *guidance_words[], const char *Register[], Label *all_label, int length_array_label)
{
    char line[MAX_LINE_LENGTH];
    char macro_name[MAX_NAME];
    int index = 0;
    int found = 1;
    char *token;
    int current_line = 0;

    while (fgets(line, sizeof(line), input_file))
    {
        current_line++;
        if ((strstr(line, "macr")) != NULL)
        {
            found = 0;
            token = strtok(line, " \t\n");
            if (token != NULL && strcmp(token, "macr") == 0)
            {
                token = strtok(NULL, " \t\n");
                if (token == NULL)
                {
                    fprintf(stderr, "Error in file %s, line %d: Missing macro name\n", file_name, current_line);
                    *no_outfile = 1;
                }
                else
                {
                    strncpy(macro_name, token, MAX_NAME - 1);
                    macro_name[MAX_NAME - 1] = '\0';
                    token = strtok(NULL, " \t\n");
                    if (token != NULL)
                    {
                        fprintf(stderr, "Error in file %s, line %d: Extraneous characters after macro name '%s'\n", file_name, current_line, macro_name);
                        *no_outfile = 1;
                        check_endmacr(&current_line, file_name, input_file);
                    }
                    else
                    {
                        found = check_macro(current_line, file_name, macro_name, instruction_words, guidance_words, Register) && macro_not_label(current_line, file_name, all_label, length_array_label, macro_name);
                        if (found == 0)
                        {
                            *no_outfile = 1;
                            check_endmacr(&current_line, file_name, input_file);
                        }
                    }
                }
            }
            if (found == 1 && *no_outfile == 0)
            {
                if (*all_macro == NULL)
                {
                    *all_macro = (Macro *)malloc((index + 1) * sizeof(Macro));
                }
                else
                {
                    *all_macro = (Macro *)realloc(*all_macro, (index + 1) * sizeof(Macro));
                }

                if (*all_macro == NULL)
                {
                    fprintf(stderr, "Error: Memory allocation failed for macros array\n");
                    fclose(input_file);
                    exit(EXIT_FAILURE);
                }

                strcpy((*all_macro)[index].name_macro, macro_name);
                value_macro(&current_line, file_name, *all_macro, index, input_file, no_outfile);

                index++;
                found = 0;
            }
        }
    }
    *length_array_macro = index;
}

/* Expands macros in the source file and writes the result to the .am file */
void replace_macro(Macro *all_macro, int length_array_macro, FILE *input_file, FILE *output_file)
{
    char *originalLine;
    char line[MAX_LINE_LENGTH];
    char *token;
    char *second_token;
    int temp = 0;
    int macro_exist = 0;

    while (fgets(line, sizeof(line), input_file))
    {
        originalLine = strdup(line);
        token = strtok(line, " \t");

        if (token && strcmp(token, "macr") == 0)
        {
            while (strstr(line, "endmacr") == NULL && fgets(line, sizeof(line), input_file) != NULL)
            {
                /* Skip macro definition lines */
            }
            macro_exist = 1;
        }

        second_token = strtok(NULL, " \t\n");
        if (token && second_token == NULL)
        {
            for (temp = 0; temp < length_array_macro; temp++)
            {
                if (strcmp(all_macro[temp].name_macro, token) == 0)
                {
                    fprintf(output_file, "%s", all_macro[temp].value_macro);
                    macro_exist = 1;
                    break;
                }
            }
        }
        if (macro_exist == 0)
        {
            fprintf(output_file, "%s", originalLine);
        }
        else
        {
            macro_exist = 0;
        }
        free(originalLine);
    }

    for (temp = 0; temp < length_array_macro; temp++)
    {
        free(all_macro[temp].value_macro);
    }
    free(all_macro);
}

int is_label(char *name_label, const char *instruction_words[], const char *guidance_words[], const char *Register[])
{
    int length_token = 0;
    int found = 0;
    char ch;

    if (name_label == NULL)
        return 0;
    ch = name_label[0];
    length_token = strlen(name_label);

    if (length_token > 31)
        return 0;

    if (name_label[length_token - 1] == ':')
    {
        if (!(islower(ch) || isupper(ch) || isdigit(ch)))
        {
            return 0;
        }
        name_label[length_token - 1] = '\0';
        found = check_label(name_label, instruction_words, guidance_words, Register);
    }
    return found;
}

int macro_not_label(int current_line, char *file_name, Label *all_label, const int length_array_label, char *macro_name)
{
    int index = 0;
    for (index = 0; index < length_array_label; index++)
    {
        if (strcmp(all_label[index].name_label, macro_name) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Macro name '%s' conflicts with an existing label\n", file_name, current_line, macro_name);
            return 0;
        }
    }
    return 1;
}

void label_name(Label **all_label, int *length_array_label, FILE *input_file, const char *instruction_words[], const char *guidance_words[], const char *Register[])
{
    char line[MAX_LINE_LENGTH];
    char *name_label;
    int length_name_label = 0;
    int index = 0;
    int found = 0;

    while (fgets(line, sizeof(line), input_file))
    {
        if (strlen(line) <= 0)
            continue;

        name_label = strtok(line, " \t\n");
        found = is_label(name_label, instruction_words, guidance_words, Register);
        if (found)
        {
            length_name_label = strlen(name_label) + 1;
            for (index = 0; index < (*length_array_label); index++)
            {
                if (strcmp((*all_label)[index].name_label, name_label) == 0)
                {
                    found = 0;
                }
            }
        }
        if (found == 0)
            continue;

        if (*length_array_label == 0)
        {
            *all_label = (Label *)malloc((*length_array_label + 1) * sizeof(Label));
        }
        else
        {
            *all_label = (Label *)realloc(*all_label, (*length_array_label + 1) * sizeof(Label));
        }

        if (*all_label == NULL)
        {
            fprintf(stderr, "Error: Memory allocation failed for labels array\n");
            fclose(input_file);
            exit(EXIT_FAILURE);
        }

        (*all_label)[*length_array_label].name_label = (char *)calloc((length_name_label + 1), sizeof(char));
        if ((*all_label)[*length_array_label].name_label == NULL)
        {
            fprintf(stderr, "Error: Memory allocation failed for label name\n");
            fclose(input_file);
            exit(EXIT_FAILURE);
        }

        strcpy((*all_label)[*length_array_label].name_label, name_label);
        (*length_array_label)++;
        found = 0;
    }
}

void free_label(Label *all_label, const int length_array_label)
{
    int index = 0;
    for (index = 0; index < length_array_label; index++)
    {
        free(all_label[index].name_label);
    }
    free(all_label);
}