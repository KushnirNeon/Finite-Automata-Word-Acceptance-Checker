#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

struct Automata 
{
    int alphabet_size;
    char *alphabet;
    int states_size;
    int start_state;
    int *final_states;
    int final_states_size;
    int ***transitions;
};

struct Automata* read_automata(FILE *file) 
{
    struct Automata* automata = malloc(sizeof(struct Automata));
    if (!automata) 
    {
        printf("Problem with memory accessing");
        exit(EXIT_FAILURE);
    }

    fscanf(file, "%d\n", &automata->alphabet_size);
    automata->alphabet = malloc((automata->alphabet_size + 1) * sizeof(char));

    fscanf(file, "%d\n", &automata->states_size);
    automata->transitions = malloc(automata->states_size * sizeof(int**));

    for (int i = 0; i < automata->states_size; i++) 
    {
        automata->transitions[i] = malloc(256 * sizeof(int*));
        for (int j = 0; j < 256; j++) 
        {
            automata->transitions[i][j] = malloc(automata->states_size * sizeof(int));
            for (int k = 0; k < automata->states_size; k++)
                automata->transitions[i][j][k] = -1;
        }
    }

    fscanf(file, "%d\n", &automata->start_state);

    fscanf(file, "%d", &automata->final_states_size);
    automata->final_states = malloc(automata->final_states_size * sizeof(int));
    for (int i = 0; i < automata->final_states_size; i++) 
    {
        fscanf(file, "%d", &automata->final_states[i]);
    }

    int i = 0;
    char symbol;
    int state, next_state;
    while (fscanf(file, "%d %c %d\n", &state, &symbol, &next_state) == 3) 
    {
        automata->transitions[state][(int)symbol][next_state] = next_state;
        if (strchr(automata->alphabet, symbol) == NULL) 
        {
            automata->alphabet[i++] = symbol;
        }
    }
    automata->alphabet[i] = '\0';

    fclose(file);
    return automata;
}

void add_state(int* states, int state) 
{
    states[state] = 1;
}

void get_next_states(struct Automata *automata, int* current_states, char symbol, int* next_states) 
{
    memset(next_states, 0, automata->states_size * sizeof(int));
    for (int i = 0; i < automata->states_size; i++) 
    {
        if (current_states[i]) 
        {
            for (int j = 0; j < automata->states_size; j++) 
            {
                if (automata->transitions[i][(int)symbol][j] != -1) 
                {
                    add_state(next_states, j);
                }
            }
        }
    }
}

bool is_final_state(struct Automata *automata, int* states) 
{
    for (int i = 0; i < automata->final_states_size; i++) 
    {
        if (states[automata->final_states[i]]) 
        {
            return true;
        }
    }
    return false;
}

bool accepts_word(struct Automata *automata, const char *word) 
{
    int* current_states = calloc(automata->states_size, sizeof(int));
    int* next_states = calloc(automata->states_size, sizeof(int));

    add_state(current_states, automata->start_state);

    for (int i = 0; i < strlen(word); i++) 
    {
        get_next_states(automata, current_states, word[i], next_states);
        memcpy(current_states, next_states, automata->states_size * sizeof(int));
    }

    bool result = is_final_state(automata, current_states);
    free(current_states);
    free(next_states);

    return result;
}

void generate_all_words(struct Automata *automata, int length, char *word, int index, bool *accepts_all) 
{
    if (!(*accepts_all)) return;
    if (index == length) 
    {
        if (!accepts_word(automata, word)) *accepts_all = false;
        return;
    }

    for (int i = 0; i < strlen(automata->alphabet); i++) 
    {
        word[index] = automata->alphabet[i];
        generate_all_words(automata, length, word, index + 1, accepts_all);
    }
}

bool accepts_all_words_of_length(struct Automata *automata, int length) 
{
    bool accepts_all = true;
    char* word = malloc((length + 1) * sizeof(char));
    word[length] = '\0';

    generate_all_words(automata, length, word, 0, &accepts_all);

    free(word);
    return accepts_all;
}

int main() 
{
    char filename[100];
    printf("Enter file's name: \n");
    FILE *file;

    do
    {
        scanf("%s", filename);
        if (strcmp(filename, "exit") == 0)
        {
            return 1;
        }

        file = fopen(filename, "r");
        if (file == NULL) 
        {
            printf("Unable to read the file. Enter file's name again or type 'exit' to stop the program: ");
        }
        else 
        {
            break;
        }
    } while (true);

    struct Automata* automata = read_automata(file);

    int length;
    printf("Enter the length of the words to check:\n");
    scanf("%d", &length);

    if (accepts_all_words_of_length(automata, length))
        printf("The automata CAN accept all words with length %d\n", length);
    else
        printf("The automata CAN'T accept all words with length %d\n", length);

    free(automata->alphabet);
    free(automata->final_states);
    for (int i = 0; i < automata->states_size; i++)
    {
        for (int j = 0; j < 256; j++) 
        {
            free(automata->transitions[i][j]);
        }
        free(automata->transitions[i]);
    }
    free(automata->transitions);
    free(automata);

    return 0;
}
