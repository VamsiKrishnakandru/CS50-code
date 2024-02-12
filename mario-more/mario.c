#include <cs50.h>
#include <stdio.h>

void print_row(int spaces, int bricks);
int get_height();

int main(void)
{
    // Get the height from the function
    int height = get_height();
    // Print a pyramid of that height
    for (int i = 0; i < height; i++)
    {
        // Print row of bricks
        print_row(height - (i + 1), i + 1);
        // Print new line
        printf("\n");
    }
}

void print_row(int spaces, int bricks)
{
    // Print spaces
    for (int i = 0; i < spaces; i++)
    {
        printf(" ");
    }

    // Print bricks
    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }
    printf("  ");
    // Print bricks
    for (int i = 0; i < bricks; i++)
    {
        printf("#");
    }
}

int get_height()
{
    // Prompt the user for the pyramid's height
    int n;
    do
    {
        n = get_int("Height: ");
    }
    while (n < 1 || n > 8);

    return n;
}
