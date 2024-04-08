#include <stdio.h>

void printArray(int arrayvar[height][width], int height, int width);

int main(void)
{
    int image[3][3] = {{1, 0, 1}, {1, 1, 1}, {1, 0, 1}};
    int copy[5][5];
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (i < 3 && j < 3 && i > 0 && j > 0)
            {
                copy[i + 1][j + 1] = image[i][j];
                continue;
            }
            if (i == 4 || i == 0 || j == 4 || j == 0)
            {
                copy[i][j] = 0;
            }
        }
    }
    printArray(image, 3, 3);
    printArray(copy, 5, 5);
    return 0;
}

void printArray(int arrayvar[height][width], int height, int width)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%i",arrayvar[i][j]);
        }
        printf("\n");
    }
}
