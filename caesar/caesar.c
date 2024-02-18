#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

bool only_digits(string key);

int main(int argc, string argv[])
{
    // Make sure program was run with just one command-line argument
    if (argc == 1 || argc > 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    if (!(only_digits(argv[1])))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    // Make sure every character in argv[1] is a digit

    // Convert argv[1] from a `string` to an `int`

    // Prompt user for plaintext

    // For each character in the plaintext:

        // Rotate the character if it's a letter

    return 0;
}

bool only_digits(string key)
{
    //Return true if string contains only digits else false
    bool var = false;
    for (int i = 0, n = strlen(key) - 1; i < n; i++)
    {
        if (isdigit(key[i]))
        {
            var = true;
        }
        else
        {
            var = false;
            return var;
        }
    }
    return var;
}
