#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string word = get_string("Write something");
    int length = strlen(word);
    for(int i = 1; i < length; i++)
    {
        if (word[i - 1] < word[i])
        {
            
        }
    }

}