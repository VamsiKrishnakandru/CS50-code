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
                copy[i][j].rgbtGreen = 0;
                copy[i][j].rgbtBlue = 0;
                copy[i][j].rgbtRed = 0;
            }
        }
    }
    printArray(image);
    printArray(copy);
    return 0;
}

void printArray(int array[])
{
    for (int i = 0; i < )
}
