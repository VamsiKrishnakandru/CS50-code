#include<stdio.h>
#include<cs50.h>

void print_row(int lenght);
void print_empty(int lenght);

int main(void)
{
    int height = get_int("Enter the height: ");

    for(int i=0; i<height; i++)
    {
        print_empty(height-(i+1));
        print_row(i+1);
        printf("\n");
    }
}

void print_row(int lenght)
{
    for(int j=0; j<lenght; j++)
        {
            printf("#");
        }
}

void print_empty(int lenght)
{
    for(int j=0; j<lenght; j++)
        {
            printf(" ");
        }
}
