#include <stdio.h>

void printArray(int *arrayvar, int height, int width);

int main(void)
{
    int image[3][3] = {{1, 0, 1}, {1, 1, 1}, {1, 0, 1}};
    int copy[5][5];
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (i < 4 && j < 4 && i > 0 && j > 0)
            {
                copy[i][j] = image[i - 1][j - 1];
                continue;
            }
            if (i == 4 || i == 0 || j == 4 || j == 0)
            {
                copy[i][j] = 0;
            }
        }
    }
    printArray((int *)image, 3, 3);
    printArray((int *)copy, 5, 5);
    return 0;
}

void printArray(int *arrayvar, int height, int width)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%i ",*((arrayvar+i*width) + j));
        }
        printf("\n");
    }
}
