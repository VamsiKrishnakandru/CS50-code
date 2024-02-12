#include<stdio.h>
#include<cs50.h>

int main(void)
{
    int height = get_int("Enter the height: ");

    for(int i=0; i<height; i++)
    {
        for(int j=0; j<i+1; j++)
        {
            printf("#");
        }
        printf("\n");
    }
}
