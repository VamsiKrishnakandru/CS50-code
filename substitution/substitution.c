#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_substitution_key(string key);
// char rotate(char c, int n);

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

    // // Convert argv[1] from a `string` to an `int`
    // int key = atoi(argv[1]);

    // // Prompt user for plaintext
    // string phrase = get_string("plaintext:  ");

    // // For each character in the plaintext:
    // printf("ciphertext: ");
    // for (int i = 0, n = strlen(phrase); i < n; i++)
    // {
    //     // Rotate the character if it's a letter
    //     char maskedChar = rotate(phrase[i], key);
    //     printf("%c", maskedChar);
    // }
    // printf("\n");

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

// char rotate(char c, int n)
// {
//     // Rotate the char by n places and return it
//     if (isalpha(c))
//     {
//         if (isupper(c))
//         {
//             // For uppercase letters
//             c = c - 'A';
//             c = (char) (((int) c + (int) n) % 26);
//             c = c + 'A';
//             return c;
//         }
//         else
//         {
//             // For lowercase letters
//             c = c - 'a';
//             c = (char) (((int) c + (int) n) % 26);
//             c = c + 'a';
//             return c;
//         }
//     }
//     return c;
// }
