#include <stdio.h>

void printArray(int array[]);

int main(void)
{
    int image[height][width] = [[1, 0 ,1], [1, 1 ,1], [1, 0 ,1]];
    int copy[height + 2][width + 2];
    for (int i = 0; i < height + 2; i++)
    {
        for (int j = 0; j < width + 2; j++)
        {
            if (i < height && j < width && i > 0 && j > 0)
            {
                copy[i + 1][j + 1] = image[i][j];
                continue;
            }
            if (i == height + 1 || i == 0 || j == width + 1 || j == 0)
            {
                copy[i][j] = 0;
            }
        }
    }
    printArray(image, height, width);
    printArray(copy, height + 2, width + 2);
    return 0;
}

void printArray(int array[], int height, int width)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            printf("%i",array[i][j]);
        }
        printf("\n");
    }
}
