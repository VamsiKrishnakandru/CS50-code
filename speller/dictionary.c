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
const unsigned int N = 1040;
unsigned int sizeofdictionary = 0;

// Hash table
node *table[N] = {NULL};

// Returns true if word is in dictionary, else false
bool check(const char *word)
{
    // Obtaining the hashcode for the word
    unsigned int hashcode = hash(word);
    // Accessing the linked list at that location
    node *trav = table[hashcode];
    // Traverse linked list, looking for the word strcasecmp
    while (trav != NULL)
    {
        if (strcasecmp(trav->word, word) == 0)
        {
            return true;
        }
        trav = trav->next;
    }
    return false;
}

// Hashes word to a number
unsigned int hash(const char *word)
{
    int wordlen = strlen(word);
    unsigned int hashcode = 0;
    int sum = 0;
    // Logic to calculate hashcode using first three letters
    if (wordlen > 3 && wordlen < LENGTH)
    {
        for (int i = 0; i < 5; i++)
        {
            sum += tolower(word[i]);
        }
    }
    else if (wordlen == 3)
    {
        for (int i = 0; i < 3; i++)
        {
            sum += tolower(word[i]);
        }
    }
    else if (wordlen == 2)
    {
        for (int i = 0; i < 2; i++)
        {
            sum += tolower(word[i]);
        }
    }
    else if (wordlen == 1)
    {
        sum = tolower(word[0]);
    }
    // Divide the group into three sections based on word length
    // Section 1 - 0 to 5 lenght
    for (int i = 1; i < N; i++)
    {
        if (wordlen > i)
        {
            hashcode = i * (N / 10) + sum % (N / 10);
        }
    }
    if (wordlen > 0 && wordlen < 4)
    {
        hashcode = sum % (N / 10);
    }
    // Section 2 - 6 to 15 lenght
    else if (wordlen >= 4 && wordlen < 8)
    {
        hashcode = (N / 10) + sum % (N / 10);
    }
    // Section 3 - 15 to 45 lenght
    else if (wordlen >= 8 && wordlen < 12)
    {
        hashcode = 2 * (N / 10) + sum % (N / 10);
    }
    // Section 3 - 15 to 45 lenght
    else if (wordlen >= 12 && wordlen < 15)
    {
        hashcode = 3 * (N / 10) + sum % (N / 10);
    }
    // Section 3 - 15 to 45 lenght
    else if (wordlen >= 15 && wordlen < 18)
    {
        hashcode = 4 * (N / 10) + sum % (N / 10);
    }
    // Section 3 - 15 to 45 lenght
    else if (wordlen >= 18 && wordlen < 22)
    {
        hashcode = 5 * (N / 10) + sum % (N / 10);
    }
    else if (wordlen >= 22 && wordlen < 26)
    {
        hashcode = 6 * (N / 10) + sum % (N / 10);
    }
    else if (wordlen >= 26 && wordlen < 30)
    {
        hashcode = 7 * (N / 10) + sum % (N / 10);
    }
    else if (wordlen >= 30 && wordlen < 35)
    {
        hashcode = 8 * (N / 10) + sum % (N / 10);
    }
    else if (wordlen >= 35 && wordlen < 45)
    {
        hashcode = 9 * (N / 10) + sum % (N / 10);
    }
    return hashcode;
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
        node *dictionary_word = (node *)malloc(sizeof(node));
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
        // create a pointer to individual table rows
        node *trav = table[i];
        // Iterate over each node in the linked list
        while (trav != NULL)
        {
            node *tmp = trav->next;
            // Free the node
            free(trav);
            trav = tmp;
        }
    }
    return true;
}
