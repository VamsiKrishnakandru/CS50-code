#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_substitution_key(string key);
char substitute(char c, string key);

int main(int argc, string argv[])
{
    // Make sure program was run with just one command-line argument
    if (argc == 1 || argc > 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    // Make sure every character in argv[1] is a substitution key
    if (!(only_substitution_key(argv[1])))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    // Prompt user for plaintext
    string phrase = get_string("plaintext:  ");

    // For each character in the plaintext:
    printf("ciphertext: ");
    for (int i = 0, n = strlen(phrase); i < n; i++)
    {
        // Rotate the character if it's a letter
        char maskedChar = substitute(phrase[i], argv[1]);
        printf("%c", maskedChar);
    }
    printf("\n");

    return 0;
}

bool only_substitution_key(string key)
{
    // Return true if string contains 26 letters and all are unique
    bool var = false;
    int size = strlen(key);
    // Checking if key is of the size 26
    if (size == 26)
    {
        for (int i = 0; i < size; i++)
        {
            // Checking if the all chars in key are alphabets
            if (isalpha(key[i]))
            {
                char loweri = tolower(key[i]);
                for (int j = 0; j < size; j++)
                {
                    // Checking if any of the chars are repeating
                    char lowerj = tolower(key[j]);
                    if (i != j && loweri == lowerj)
                    {
                        var = false;
                        return false;
                    }
                    else if (i != j)
                    {
                        var = true;
                    }
                }
            }
            else
            {
                var = false;
                return var;
            }
        }
        return var;
    }
    return var;
}

char substitute(char c, string key)
{
    // Substitute the char with corresponding letter in the key
    // Checking if the char is alphabet
    if (isalpha(c))
    {
        if (isupper(c))
        {
            // For uppercase letters
            c = c - 'A';
            int index = (int) toupper(c);
            c = key[index];
            c = c + 'A';
            return c;
        }
        else
        {
            // For lowercase letters
            c = c - 'a';
            int index = (int) tolower(c);
            c = key[index];
            c = c + 'a';
            return c;
        }
    }
    return c;
}
