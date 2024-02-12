#include<stdio.h>
#include<cs50.h>

void print_row(int lenght);

int main(void)
{
    int height = get_int("Enter the height: ");

    for(int i=0; i<height; i++)
    {
        print_row(i);
        printf("\n");
    }
}

void print_row(int lenght)
{
    for(int j=0; j<lenght+1; j++)
        {
            printf("#");
        }
}
