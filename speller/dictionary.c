// Implements a dictionary's functionality

#include <ctype.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

// Represents a node in a hash table
typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

// TODO: Choose number of buckets in hash table
const unsigned int N = 26;

// Hash table
node *table[N];

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // TODO
    int h = hash(word);
    node *cursor;
    for (cursor = table[h]; cursor != NULL; cursor = cursor->next)
    {
        if (strcasecmp(cursor->word, word) == 0)
        {
            return true;
        }
    }

    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    // TODO: Improve this hash function
    // return toupper(word[0]) - 'A';

    float l = strlen(word); // new improved hash funtion, returns avg ascii value of the word
    int asciisum = 0;
    for (int i = 0; i < l; i++)
    {
        if (isalpha(word[i]))
        {
            asciisum += toupper(word[i]) - 'A';
        }
    }
    int avg = round(asciisum / l);
    unsigned int toreturn = (int) (avg % N);
    return toreturn;
}

int noofwords = 0; // for using in the size funtion

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // TODO
    for (int i = 0; i < N; i++) // we need to make every pointer in table point to null. this was
                                // not there before. I added it.
    {
        table[i] = NULL;
    }

    FILE *dict = fopen(dictionary, "r");
    if (dict == NULL)
    {
        return false;
    }

    char wordstore[LENGTH + 1];
    while (fscanf(dict, "%s", wordstore) != EOF) // reading every word one by one
    {
        node *new = malloc(sizeof(node)); // creating new node to store the word
        if (new == NULL)
        {
            return false;
        }

        noofwords++; // for using in the size function

        strcpy(new->word, wordstore); // putting the word into new node

        unsigned int n = hash(new->word);
        new->next = table[n];
        table[n] = new; // adding the new word to hash table
    }

    fclose(dict);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{
    // TODO
    if (noofwords > 0)
    {
        return noofwords;
    }
    return 0;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // TODO
    node *tmp;
    node *cursor;

    for (int i = 0; i < N; i++)
    {
        cursor = table[i];
        while (cursor != NULL)
        {
            tmp = cursor;
            cursor = cursor->next;
            free(tmp);
        }
    }

    return true;
}

// there was segmentation fault problem because the hash functioon was returning values out of
// bounds(0 to 25). fixed it by %N at last
