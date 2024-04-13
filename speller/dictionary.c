// Implements a dictionary's functionality

#include <ctype.h>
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
const unsigned int N = 459270;

// Created global variables to track
unsigned int sizeofdictionary = 0;

// Hash table
node *table[N] = {NULL};
node *prevtrav;
char prevword[LENGTH + 1] = "";

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Checking with previous word
    if (strlen(prevword) != 0 && strcasecmp(prevword, word))
    {
        if (prevtrav == NULL)
        {
            return false;
        }
        else
        {
            printf("%s", prevword);
            printf("%s", word);
            return true;
        }
    }
    // Accessing the linked list at that location
    node *trav = table[hash(word)];
    // Traverse linked list, looking for the word strcasecmp
    while (trav != NULL)
    {
        if (strcasecmp(trav->word, word) == 0)
        {
            strcpy(prevword, word);
            prevtrav = trav;
            return true;
        }
        trav = trav->next;
    }
    strcpy(prevword, word);
    prevtrav = trav;
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    int wordlen = strlen(word);
    int sum = 0;
    // Logic to calculate hashcode using first three letters
    for (int i = 0; i < wordlen; i++)
    {
        if (word[i] == '\'')
        {
            sum += ((i + 1) * (27));
        }
        else
        {
            sum += ((i + 1) * (tolower(word[i]) - 'a' + 1));
        }
    }
    return (wordlen - 1) * (N / LENGTH) + sum % (N / LENGTH);
}

// Loads dictionary into memory, returning true if successful, else false
bool load(const char *dictionary)
{
    // Open the dictionary file
    FILE *source = fopen(dictionary, "r");
    if (source == NULL)
    {
        printf("failed to allocate memory to file pointer");
        return false;
    }

    // create a buffer to store the word read from the file
    char *word = calloc((LENGTH + 1), sizeof(char));
    if (word == NULL)
    {
        printf("failed to allocate memory to word");
        fclose(source);
        return false;
    }

    // Read each word in the file
    while (fscanf(source, "%s", word) != EOF)
    {
        // Add each word to the hash table
        node *dictionary_word = (node *) malloc(sizeof(node));
        if (dictionary_word == NULL)
        {
            printf("failed to allocate memory to dictionary word");
            fclose(source);
            free(word);
            return false;
        }
        strcpy(dictionary_word->word, word);
        unsigned int hashcode = hash(word);
        sizeofdictionary++;
        if (table[hashcode] == NULL)
        {
            table[hashcode] = dictionary_word;
            dictionary_word->next = NULL;
        }
        else
        {
            dictionary_word->next = table[hashcode];
            table[hashcode] = dictionary_word;
        }
    }

    // Close the dictionary file
    fclose(source);
    free(word);
    return true;
}

// Returns number of words in dictionary if loaded, else 0 if not yet loaded
unsigned int size(void)
{

    return sizeofdictionary;
}

// Unloads dictionary from memory, returning true if successful, else false
bool unload(void)
{
    // Iterate over each row in hash table
    for (int i = 0; i < N; i++)
    {
        // Iterate over each node in the linked list
        while (table[i] != NULL)
        {
            node *tmp = table[i]->next;
            // Free the node
            free(table[i]);
            table[i] = tmp;
        }
    }
    return true;
}
