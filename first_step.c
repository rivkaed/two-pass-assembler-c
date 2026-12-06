#include "first_step.h"

/* Validates an .entry directive line */
static int check_entry(int current_line, char *name_file, char *line, Label *all_label, int length_array_label, int index_entry, Entry *all_entry, int index_extern, Extern *all_extern)
{
    int index = 0;
    int correct = 0;
    char *token;

    token = strtok(line, " \t\n");
    token = strtok(NULL, " \t\n");

    if (token == NULL)
    {
        fprintf(stderr, "Error in file %s, line %d: Missing label after .entry\n", name_file, current_line);
        return 0;
    }
    for (index = 0; index < index_entry; index++)
    {
        if (strcmp(token, all_entry[index].name_label) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Label '%s' is already declared as .entry\n", name_file, current_line, token);
            return 0;
        }
    }
    for (index = 0; index < index_extern; index++)
    {
        if (strcmp(token, all_extern[index].name_label) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Label '%s' cannot be both .entry and .extern\n", name_file, current_line, token);
            return 0;
        }
    }
    for (index = 0; index < length_array_label; index++)
    {
        if (strcmp(token, all_label[index].name_label) == 0)
            correct = 1;
    }
    if (correct == 0)
    {
        fprintf(stderr, "Error in file %s, line %d: Label '%s' is not defined in the file\n", name_file, current_line, token);
        return 0;
    }

    token = strtok(NULL, " \t\n");
    if (token != NULL)
    {
        fprintf(stderr, "Error in file %s, line %d: Extraneous characters after .entry label\n", name_file, current_line);
        return 0;
    }
    return 1;
}

/* Validates an .extern directive line */
static int check_extern(int current_line, char *name_file, char *line, Label *all_label, int length_array_label, int index_extern, Extern *all_extern, int index_entry, Entry *all_entry)
{
    int index = 0;
    char *token;

    token = strtok(line, " \t\n");
    token = strtok(NULL, " \t\n");

    if (token == NULL)
    {
        fprintf(stderr, "Error in file %s, line %d: Missing label after .extern\n", name_file, current_line);
        return 0;
    }
    for (index = 0; index < index_extern; index++)
    {
        if (strcmp(token, all_extern[index].name_label) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Label '%s' is already declared as .extern\n", name_file, current_line, token);
            return 0;
        }
    }
    for (index = 0; index < index_entry; index++)
    {
        if (strcmp(token, all_entry[index].name_label) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: Label '%s' cannot be both .extern and .entry\n", name_file, current_line, token);
            return 0;
        }
    }
    for (index = 0; index < length_array_label; index++)
    {
        if (strcmp(token, all_label[index].name_label) == 0)
        {
            fprintf(stderr, "Error in file %s, line %d: External label '%s' cannot be defined locally\n", name_file, current_line, token);
            return 0;
        }
    }

    token = strtok(NULL, " \t\n");
    if (token != NULL)
    {
        fprintf(stderr, "Error in file %s, line %d: Extraneous characters after .extern label\n", name_file, current_line);
        return 0;
    }
    return 1;
}

/* Trims leading and trailing whitespace in-place */
static void removing_whitespace(char *token)
{
    char *start = token;
    char *end;

    while (isspace((unsigned char)*start))
        start++;

    if (*start == '\0')
    {
        *token = '\0';
        return;
    }

    end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char)*end))
        end--;

    *(end + 1) = '\0';
    memmove(token, start, strlen(start) + 1);
}

/* Extracts the operands portion of an assembly line */
static void Splitting_string(char *line, int found_label, char *new_line)
{
    char *token;
    new_line[0] = '\0';
    token = strtok(line, " \t\n");
    if (found_label == 1)
    {
        token = strtok(NULL, " \t\n");
    }
    token = strtok(NULL, " \t\n");
    if (token == NULL)
        new_line[0] = '\0';
    while (token != NULL)
    {
        strcat(new_line, token);
        strcat(new_line, " ");
        token = strtok(NULL, " \t\n");
    }
}

static void replace_num(int **array_num, int *index_num, int num)
{
    if (*array_num == NULL)
    {
        *array_num = (int *)calloc(1, sizeof(int));
        if (*array_num == NULL)
        {
            fprintf(stderr, "Error: Memory allocation failed\n");
            exit(EXIT_FAILURE);
        }
    }
    else
    {
        *array_num = (int *)realloc(*array_num, (*index_num + 1) * sizeof(int));
        if (*array_num == NULL)
        {
            fprintf(stderr, "Error: Memory reallocation failed\n");
            exit(EXIT_FAILURE);
        }
    }

    (*array_num)[*index_num] = num;
    (*index_num)++;
}

static void replace_string(char *name_label_data, Data *all_data, int *index_data, char *new_line, int found_label)
{
    int length = strlen(new_line) - 1;

    all_data[*index_data].string = (char *)calloc(length, sizeof(char));
    strncpy(all_data[*index_data].string, new_line + 1, length - 1);
    all_data[*index_data].string[length - 1] = '\0';

    if (found_label == 1)
    {
        all_data[*index_data].name_label = (char *)calloc(strlen(name_label_data) + 1, sizeof(char));
        strcpy(all_data[*index_data].name_label, name_label_data);
    }
    else
    {
        all_data[*index_data].name_label = (char *)calloc(3, sizeof(char));
        strcpy(all_data[*index_data].name_label, "no");
    }

    all_data[*index_data].size = length;
    all_data[*index_data].number_data = NULL;
    (*index_data)++;
}

static int is_digit(int current_line, char *name_file, char *token, int **array_num, int *index_num)
{
    char *endptr;
    char *check_error;
    long int num = 0;

    removing_whitespace(token);
    if (token[0] == '\0')
    {
        fprintf(stderr, "Error in file %s, line %d: Missing numeric value\n", name_file, current_line);
        return 0;
    }
    num = strtol(token, &endptr, 10);

    if (endptr == token)
    {
        fprintf(stderr, "Error in file %s, line %d: Invalid numeric argument\n", name_file, current_line);
        return 0;
    }
    else if (*endptr != '\0')
    {
        check_error = strtok(token, " \t\n");
        if (check_error == NULL)
        {
            fprintf(stderr, "Error in file %s, line %d: Missing numeric argument\n", name_file, current_line);
            return 0;
        }
        else
        {
            fprintf(stderr, "Error in file %s, line %d: Invalid characters or missing comma\n", name_file, current_line);
            return 0;
        }
    }
    replace_num(array_num, index_num, (int)num);
    return 1;
}

static void update_address_instrc(char *name_file, int current_line, char *name_label_data, Label *all_label, int length_array_label, int IC)
{
    int index = 0;
    for (index = 0; index < length_array_label; index++)
    {
        if (strcmp(all_label[index].name_label, name_label_data) == 0)
        {
            all_label[index].address_label = IC;
            return;
        }
    }
    fprintf(stderr, "Error in file %s, line %d: Undefined label '%s'\n", name_file, current_line, name_label_data);
}

static void enter_label_instruct(char **array_label_instruct, int *index_label_instruct, char *name_label_data)
{
    if (*array_label_instruct == NULL)
    {
        *array_label_instruct = (char *)calloc(strlen(name_label_data) + 2, sizeof(char));
    }
    else
    {
        *array_label_instruct = (char *)realloc(*array_label_instruct, strlen(*array_label_instruct) + strlen(name_label_data) + 2);
    }

    if (*array_label_instruct == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed for instruction labels\n");
        exit(EXIT_FAILURE);
    }

    strcat(*array_label_instruct, name_label_data);
    strcat(*array_label_instruct, "\n");
    (*index_label_instruct)++;
}

static int check_label_ins(int current_line, char *name_file, Label *all_label, int index_label, Extern *all_extern, int index_extern, char *name_label_instruct)
{
    int index = 0;
    for (index = 0; index < index_label; index++)
    {
        if (strcmp(all_label[index].name_label, name_label_instruct) == 0)
            return 1;
    }
    for (index = 0; index < index_extern; index++)
    {
        if (strcmp(all_extern[index].name_label, name_label_instruct) == 0)
            return 1;
    }
    fprintf(stderr, "Error in file %s, line %d: Invalid or undefined operand label '%s'\n", name_file, current_line, name_label_instruct);
    return 0;
}

/* Validates and parses a .data directive */
int check_data(int current_line, char *name_file, char *line, int found_label, int *count_of_num, int **array_num, int *index_num)
{
    int correct = 0;
    char *end;
    char new_line[MAX_LINE_LENGTH];
    char *token;

    Splitting_string(line, found_label, new_line);
    token = new_line;
    if (new_line[0] == '\0')
    {
        fprintf(stderr, "Error in file %s, line %d: Missing values after .data\n", name_file, current_line);
        return 0;
    }
    else if (strchr(new_line, ',') == NULL)
    {
        correct = is_digit(current_line, name_file, new_line, array_num, index_num);
        if (correct == 0)
            return 0;
        (*count_of_num)++;
    }
    else
    {
        while ((end = strchr(token, ',')) != NULL)
        {
            *end = '\0';
            if (token[0] == '\0')
            {
                fprintf(stderr, "Error in file %s, line %d: Missing value before comma\n", name_file, current_line);
                return 0;
            }
            correct = is_digit(current_line, name_file, token, array_num, index_num);
            if (correct == 0)
                return 0;
            (*count_of_num)++;
            token = end + 1;
        }

        correct = is_digit(current_line, name_file, token, array_num, index_num);
        if (correct == 0)
            return 0;
        (*count_of_num)++;
    }
    return 1;
}

void replace_data(char *name_label_data, Data *all_data, int *index_data, int count_of_num, int *array_num, int index_num, int found_label)
{
    int index = 0;
    all_data[*index_data].number_data = (int *)calloc(index_num, sizeof(int));
    for (index = 0; index < index_num; index++)
    {
        all_data[*index_data].number_data[index] = array_num[index];
    }

    if (found_label == 1)
    {
        all_data[*index_data].name_label = (char *)calloc(strlen(name_label_data) + 1, sizeof(char));
        strcpy(all_data[*index_data].name_label, name_label_data);
    }
    else
    {
        all_data[*index_data].name_label = (char *)calloc(3, sizeof(char));
        strcpy(all_data[*index_data].name_label, "no");
    }

    all_data[*index_data].size = count_of_num;
    all_data[*index_data].string = NULL;
    (*index_data)++;
}

/* Validates and parses a .string directive */
int check_string(int current_line, char *name_file, char *line, int found_label, char *name_label_data, Data *all_data, int *index_data)
{
    int len = 0;
    char new_line[MAX_LINE_LENGTH] = "";

    Splitting_string(line, found_label, new_line);
    removing_whitespace(new_line);
    len = strlen(new_line);

    if (new_line[0] == '"')
    {
        if (len > 1 && new_line[len - 1] == '"')
        {
            replace_string(name_label_data, all_data, index_data, new_line, found_label);
            return 1;
        }
        else
        {
            fprintf(stderr, "Error in file %s, line %d: Missing closing quotation mark in .string\n", name_file, current_line);
        }
    }
    else
    {
        fprintf(stderr, "Error in file %s, line %d: Missing opening quotation mark in .string\n", name_file, current_line);
    }
    return 0;
}

/* Counts total .data and .string directives to allocate data table */
void commands_data(FILE *input_file, int *counter_all_data, Label *all_label, int length_array_label, Data **all_data)
{
    char *token;
    char line[MAX_LINE_LENGTH];
    int index = 0;

    while (fgets(line, sizeof(line), input_file))
    {
        token = strtok(line, " \t\n:");
        if (token == NULL)
            continue;
        for (index = 0; index < length_array_label; index++)
        {
            if (strcmp(token, all_label[index].name_label) == 0)
            {
                token = strtok(NULL, " \t\n");
                break;
            }
        }
        if (token != NULL && ((strcmp(token, ".data") == 0) || (strcmp(token, ".string") == 0)))
            (*counter_all_data)++;
    }
    if (*counter_all_data > 0)
    {
        *all_data = (Data *)malloc(*counter_all_data * sizeof(Data));
        if (*all_data == NULL)
        {
            fprintf(stderr, "Error: Memory allocation failed for data table\n");
            fclose(input_file);
            exit(EXIT_FAILURE);
        }
    }
}

int found_entry(int current_line, char *name_file, char *line, Entry **all_entry, int *index_entry, int found_label, Label *all_label, int length_array_label, Extern *all_extern, int index_extern)
{
    char *token;
    int correct = 0;
    char *copy_line;

    if (found_label == 1)
        fprintf(stderr, "Warning in file %s, line %d: Label before .entry directive is ignored\n", name_file, current_line);

    copy_line = strdup(line);
    correct = check_entry(current_line, name_file, copy_line, all_label, length_array_label, *index_entry, *all_entry, index_extern, all_extern);
    free(copy_line);
    if (correct == 0)
        return 0;

    token = strtok(line, " \t\n");
    if (token == NULL)
        return 0;
    token = strtok(NULL, " \t\n");

    if (*all_entry == NULL)
        *all_entry = (Entry *)malloc((*index_entry + 1) * sizeof(Entry));
    else
        *all_entry = (Entry *)realloc(*all_entry, (*index_entry + 1) * sizeof(Entry));

    if (*all_entry == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed for entry table\n");
        exit(EXIT_FAILURE);
    }

    (*all_entry)[*index_entry].name_label = (char *)calloc(strlen(token) + 1, sizeof(char));
    strcpy((*all_entry)[*index_entry].name_label, token);
    (*all_entry)[*index_entry].address_label = 0;
    (*index_entry)++;

    return 1;
}

void free_entry(Entry *all_entry, const int index_entry)
{
    int index = 0;
    for (index = 0; index < index_entry; index++)
    {
        free(all_entry[index].name_label);
    }
    free(all_entry);
}

int found_extern(int current_line, char *name_file, char *line, Extern **all_extern, int *index_extern, int found_label, Label *all_label, int length_array_label, Entry *all_entry, int index_entry)
{
    char *token;
    int correct = 0;
    char *copy_line;

    if (found_label == 1)
        fprintf(stderr, "Warning in file %s, line %d: Label before .extern directive is ignored\n", name_file, current_line);

    copy_line = strdup(line);
    correct = check_extern(current_line, name_file, copy_line, all_label, length_array_label, *index_extern, *all_extern, index_entry, all_entry);
    free(copy_line);
    if (correct == 0)
        return 0;

    token = strtok(line, " \t\n");
    if (token == NULL)
        return 0;
    token = strtok(NULL, " \t\n");

    if (*all_extern == NULL)
        *all_extern = (Extern *)malloc((*index_extern + 1) * sizeof(Extern));
    else
        *all_extern = (Extern *)realloc(*all_extern, (*index_extern + 1) * sizeof(Extern));

    if (*all_extern == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed for extern table\n");
        exit(EXIT_FAILURE);
    }

    (*all_extern)[*index_extern].name_label = (char *)calloc(strlen(token) + 1, sizeof(char));
    strcpy((*all_extern)[*index_extern].name_label, token);
    (*all_extern)[*index_extern].address_label = NULL;
    (*all_extern)[*index_extern].size = 0;
    (*index_extern)++;

    return 1;
}

void free_extern(Extern *all_extern, const int index_extern)
{
    int index = 0;
    for (index = 0; index < index_extern; index++)
    {
        free(all_extern[index].name_label);
        if (all_extern[index].address_label != NULL)
            free(all_extern[index].address_label);
    }
    free(all_extern);
}

/* Instruction lookup table: {name, opcode, operands, valid_src_modes, valid_dest_modes} */
Command commands[] = {
    {"mov",  "0000", 2, {0, 1, 2, 3}, {1, 2, 3, -1}},
    {"cmp",  "0001", 2, {0, 1, 2, 3}, {0, 1, 2, 3}},
    {"add",  "0010", 2, {0, 1, 2, 3}, {1, 2, 3, -1}},
    {"sub",  "0011", 2, {0, 1, 2, 3}, {1, 2, 3, -1}},
    {"lea",  "0100", 2, {1, -1, -1, -1}, {1, 2, 3, -1}},
    {"clr",  "0101", 1, {-1, -1, -1, -1}, {1, 2, 3, -1}},
    {"not",  "0110", 1, {-1, -1, -1, -1}, {1, 2, 3, -1}},
    {"inc",  "0111", 1, {-1, -1, -1, -1}, {1, 2, 3, -1}},
    {"dec",  "1000", 1, {-1, -1, -1, -1}, {1, 2, 3, -1}},
    {"jmp",  "1001", 1, {-1, -1, -1, -1}, {1, 2, -1, -1}},
    {"bne",  "1010", 1, {-1, -1, -1, -1}, {1, 2, -1, -1}},
    {"red",  "1011", 1, {-1, -1, -1, -1}, {1, 2, 3, -1}},
    {"prn",  "1100", 1, {-1, -1, -1, -1}, {0, 1, 2, 3}},
    {"jsr",  "1101", 1, {-1, -1, -1, -1}, {1, 2, -1, -1}},
    {"rts",  "1110", 0, {-1, -1, -1, -1}, {-1, -1, -1, -1}},
    {"stop", "1111", 0, {-1, -1, -1, -1}, {-1, -1, -1, -1}}
};

int instruct(char **array_label_instruct, int *index_label_instruct, char *name_label_data, Label *all_label, int length_array_label, char *name_command, char *line, int *ic, char (*code)[MEMORY_SIZE][16], char *name_file, int line_num, int found_label, Extern *all_extern, int index_extern)
{
    int size = 0;
    int valid = 0;
    int num_op = 0;
    char new_line[MAX_LINE_LENGTH];

    if (found_label == 1)
    {
        update_address_instrc(name_file, line_num, name_label_data, all_label, length_array_label, *ic);
    }
    Splitting_string(line, found_label, new_line);
    if (strcmp(name_command, "stop") != 0 && strcmp(name_command, "rts") != 0)
    {
        valid = validateComma(new_line, name_command);
        if (valid == FALSE)
        {
            fprintf(stderr, "Error in file %s, line %d: Invalid comma placement\n", name_file, line_num);
            return 0;
        }
    }
    num_op = num_operand(new_line);
    size = sizeof(commands) / sizeof(commands[0]);
    return chek_instruct(array_label_instruct, index_label_instruct, name_label_data, num_op, name_command, new_line, size, code, ic, name_file, line_num, all_label, length_array_label, all_extern, index_extern);
}

int validateComma(char *inputStr, char *identifier)
{
    int commaCount = 0;
    int index = 0;
    char *commaPosition = NULL;
    int isValid = TRUE;

    if ((commaPosition = strchr(identifier, ',')) != NULL)
    {
        *commaPosition = ' ';
        isValid = FALSE;
    }

    if (!strcmp(identifier, ".string"))
        return isValid;

    while (inputStr[index] != '\0' && inputStr[index] != EOF && inputStr[index] != '\n')
    {
        if (inputStr[index] == ',')
        {
            inputStr[index] = ' ';
            if (commaCount == 0)
                isValid = FALSE;
            else
                commaCount = 0;
        }
        else if (inputStr[index] != ' ')
        {
            if (commaCount && inputStr[index - 1] == ' ')
                isValid = FALSE;
            commaCount = 1;
        }
        index++;
    }

    if (commaCount == 0 && inputStr != NULL)
    {
        isValid = FALSE;
    }

    return isValid;
}

int num_operand(char *line)
{
    char *token;
    int count = 0;
    char line_copy[MAX_LINE_LENGTH];

    strncpy(line_copy, line, MAX_LINE_LENGTH - 1);
    line_copy[MAX_LINE_LENGTH - 1] = '\0';

    token = strtok(line_copy, " ,");
    while (token != NULL)
    {
        count++;
        token = strtok(NULL, " ,");
    }
    return count;
}

int chek_instruct(char **array_label_instruct, int *index_label_instruct, char *name_label_data, int num_op, char *name_command, char *line, int size, char (*code)[MEMORY_SIZE][16], int *ic, char *name_file, int line_num, Label *all_label, int index_label, Extern *all_extern, int index_extern)
{
    char are[] = "100";
    char *token_check1;
    char *token_check2;
    int i = 0, j = 0;
    int found = 0;
    int type_source = -1;
    int type_dest = -1;
    char *binum;
    int correct = 0;

    while (i < size && found == 0)
    {
        if (strcmp(commands[i].name, name_command) == 0)
            found = 1;
        if (found == 0)
            i++;
    }

    if (commands[i].num_operands != num_op)
    {
        fprintf(stderr, "Error in file %s, line %d: Operand count mismatch for '%s'\n", name_file, line_num, name_command);
        return 0;
    }

    found = 0;
    if (num_op == 0)
        found = 1;

    if (num_op == 1)
    {
        token_check1 = strtok(line, " \t");
        type_dest = type_check(token_check1, line_num, name_file);

        if (type_dest == ERROR_IN)
            return 0;

        if (type_dest == 1)
        {
            update_address_extern(all_extern, index_extern, *ic + 1, token_check1);
            correct = check_label_ins(line_num, name_file, all_label, index_label, all_extern, index_extern, token_check1);
            if (correct == 1)
                enter_label_instruct(array_label_instruct, index_label_instruct, token_check1);
            else
                return 0;
        }
        for (j = 0; j < 4; j++)
        {
            if (commands[i].valid_dest_modes[j] == type_dest)
                found = 1;
        }
    }

    if (num_op == 2)
    {
        token_check1 = strtok(line, " \t");
        type_source = type_check(token_check1, line_num, name_file);

        if (type_source == ERROR_IN)
            return 0;

        if (type_source == 1)
        {
            update_address_extern(all_extern, index_extern, *ic + 1, token_check1);
            correct = check_label_ins(line_num, name_file, all_label, index_label, all_extern, index_extern, token_check1);
            if (correct == 1)
                enter_label_instruct(array_label_instruct, index_label_instruct, token_check1);
            else
                return 0;
        }
        for (j = 0; j < 4; j++)
        {
            if (commands[i].valid_source_modes[j] == type_source)
                found = 1;
        }

        token_check2 = strtok(NULL, " \t");
        type_dest = type_check(token_check2, line_num, name_file);

        if (type_dest == ERROR_IN)
            return 0;

        if (type_dest == 1)
        {
            update_address_extern(all_extern, index_extern, *ic + 2, token_check2);
            correct = check_label_ins(line_num, name_file, all_label, index_label, all_extern, index_extern, token_check2);
            if (correct == 1)
                enter_label_instruct(array_label_instruct, index_label_instruct, token_check2);
            else
                return 0;
        }

        found = 0;
        for (j = 0; j < 4; j++)
        {
            if (commands[i].valid_dest_modes[j] == type_dest)
                found = 1;
        }
    }

    if (found != 1)
    {
        fprintf(stderr, "Error in file %s, line %d: Invalid addressing mode for '%s'\n", name_file, line_num, name_command);
        return 0;
    }

    /* Encode first instruction word */
    strcpy((*code)[*ic], "000000000000000");
    strncpy((*code)[*ic], commands[i].opcode, 4);
    if (type_source != -1)
        (*code)[*ic][7 - type_source] = '1';
    if (type_dest != -1)
        (*code)[*ic][11 - type_dest] = '1';
    strcpy(&((*code)[*ic][12]), are);
    (*ic)++;
    strcpy((*code)[*ic], "000000000000000");

    /* Encode operand words */
    if (num_op > 0)
    {
        if ((type_dest == 0 && num_op == 1) || (type_source == 0 && num_op == 2))
        {
            binum = binNum(atoi(&(token_check1[1])), 12);
            strncpy((*code)[*ic], binum, 12);
            strcpy(&((*code)[*ic][12]), are);
            free(binum);
        }
        else if ((type_dest == 1 && num_op == 1) || (type_source == 1 && num_op == 2))
        {
            strcpy((*code)[*ic], "???????????????");
        }
        else
        {
            if (num_op == 1 || (num_op == 2 && (type_dest == 2 || type_dest == 3)))
            {
                if (type_dest == 2)
                    binum = binNum(atoi(&(token_check1[2])), 3);
                if (type_dest == 3)
                    binum = binNum(atoi(&(token_check1[1])), 3);
                strncpy(&((*code)[*ic][9]), binum, 3);
                free(binum);
            }

            if (num_op == 2 && (type_source == 2 || type_source == 3))
            {
                if (type_source == 2)
                    binum = binNum(atoi(&(token_check1[2])), 3);
                if (type_source == 3)
                    binum = binNum(atoi(&(token_check1[1])), 3);
                strncpy(&((*code)[*ic][6]), binum, 3);
                free(binum);
            }
            strcpy(&((*code)[*ic][12]), are);
        }

        (*ic)++;
        strcpy((*code)[*ic], "000000000000000");

        if (num_op == 2 && !((type_dest == 2 || type_dest == 3) && (type_source == 2 || type_source == 3)))
        {
            if (type_dest == 0)
            {
                binum = binNum(atoi(&(token_check2[1])), 12);
                strncpy((*code)[*ic], binum, 12);
                strcpy(&((*code)[*ic][12]), are);
                free(binum);
            }
            else if (type_dest == 1)
            {
                strcpy((*code)[*ic], "???????????????");
            }
            else if (type_dest == 2 || type_dest == 3)
            {
                if (type_dest == 2)
                    binum = binNum(atoi(&(token_check2[2])), 3);
                if (type_dest == 3)
                    binum = binNum(atoi(&(token_check2[1])), 3);
                strncpy(&((*code)[*ic][9]), binum, 3);
                free(binum);
                strcpy(&((*code)[*ic][12]), are);
            }
            (*ic)++;
            strcpy((*code)[*ic], "000000000000000");
        }
    }
    return 1;
}

int type_check(char *token, int line_num, char *name_file)
{
    int i = 1;
    const char *Register[] = {
        "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7", "PSW"};
    int numRegisters = sizeof(Register) / sizeof(Register[0]);

    if (token[0] == '#')
    {
        if (token[1] == '-' || isdigit((unsigned char)token[1]))
        {
            i = (token[1] == '-') ? 2 : 1;
            while (token[i] != '\0')
            {
                if (!isdigit((unsigned char)token[i]))
                {
                    fprintf(stderr, "Error in file %s, line %d: Invalid immediate value '%s'\n", name_file, line_num, token);
                    return ERROR_IN;
                }
                i++;
            }
            return 0; /* Immediate addressing */
        }
        else
        {
            fprintf(stderr, "Error in file %s, line %d: Invalid immediate operand '%s'\n", name_file, line_num, token);
            return ERROR_IN;
        }
    }
    if (token[0] == '*')
    {
        for (i = 0; i < numRegisters; i++)
        {
            if (strcmp(token + 1, Register[i]) == 0)
                return 2; /* Indirect register addressing */
        }
        fprintf(stderr, "Error in file %s, line %d: Unknown register '%s'\n", name_file, line_num, token);
        return ERROR_IN;
    }

    for (i = 0; i < numRegisters; i++)
    {
        if (strcmp(token, Register[i]) == 0)
            return 3; /* Direct register addressing */
    }

    return 1; /* Direct label addressing */
}

char *binNum(int x, int sizeArray)
{
    char *binArray;
    int i = 0;
    unsigned int mask = (1 << (sizeArray - 1));
    binArray = (char *)malloc(sizeArray + 1);

    while (i < sizeArray)
    {
        binArray[i] = ((x & mask) != 0) ? '1' : '0';
        mask = mask >> 1;
        i++;
    }
    binArray[i] = '\0';
    return binArray;
}