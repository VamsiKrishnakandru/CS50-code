#include <stdio.h>
#include <cs50.h>

int main(void)
{
    // Get size of grid


    //Print the grid of brics
    for(int i=0; i<n; i++)
    {
        for(int j=0; j<n; j++)
        {
            printf("#");
        }
        printf("\n");
    }
    printf("\n");
}

int get_size(void)
{
    int n;
    do
    {
        n = get_int("Size: ");
    }
    while (n < 1);
    return n;
}