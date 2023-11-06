#include <cs50.h>
#include <stdio.h>
#include <string.h>

int main(void)
{
    string s = get_string("s: ");
    string t = get_string("t: ");

    if (strcmp(s, t) == 0clear)
    {
        printf("Same\n");
    }
    else
    {
        printf("Different\n");
    }
}