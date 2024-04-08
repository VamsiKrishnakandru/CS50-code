#include "helpers.h"
#include <math.h>

int lesserOf(int value1, int value2);

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // take average of red, green, and blue
            int avg = (int) round(
                (image[i][j].rgbtGreen + image[i][j].rgbtBlue + image[i][j].rgbtRed) / 3.0);

            // Update pixel values
            image[i][j].rgbtGreen = avg;
            image[i][j].rgbtBlue = avg;
            image[i][j].rgbtRed = avg;
        }
    }
    return;
}

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Compute  sepis values
            int red = (int) round(0.393 * image[i][j].rgbtRed + 0.769 * image[i][j].rgbtGreen +
                                  0.189 * image[i][j].rgbtBlue);
            int green = (int) round(0.349 * image[i][j].rgbtRed + 0.686 * image[i][j].rgbtGreen +
                                    0.168 * image[i][j].rgbtBlue);
            int blue = (int) round(0.272 * image[i][j].rgbtRed + 0.534 * image[i][j].rgbtGreen +
                                   0.131 * image[i][j].rgbtBlue);

            // Update pixel values
            image[i][j].rgbtGreen = lesserOf(255, green);
            image[i][j].rgbtBlue = lesserOf(255, blue);
            image[i][j].rgbtRed = lesserOf(255, red);
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Loop over all pixels
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width / 2; j++)
        {
            // Swap pixels
            int green = image[i][j].rgbtGreen;
            int blue = image[i][j].rgbtBlue;
            int red = image[i][j].rgbtRed;
            image[i][j].rgbtGreen = image[i][width - 1 - j].rgbtGreen;
            image[i][j].rgbtBlue = image[i][width - 1 - j].rgbtBlue;
            image[i][j].rgbtRed = image[i][width - 1 - j].rgbtRed;
            image[i][width - 1 - j].rgbtGreen = green;
            image[i][width - 1 - j].rgbtBlue = blue;
            image[i][width - 1 - j].rgbtRed = red;
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // Create a copy of image
    RGBTRIPLE copy[height][width];
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            if ((i > 0 && i < height - 1) && (j > 0 && j < width - 1))
            {
                image[i][j].rgbtGreen = (int) round(
                    (copy[i][j].rgbtGreen + copy[i + 1][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                     copy[i][j + 1].rgbtGreen + copy[i][j - 1].rgbtGreen +
                     copy[i + 1][j - 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen +
                     copy[i - 1][j - 1].rgbtGreen + copy[i - 1][j + 1].rgbtGreen) /
                    9.0);
                image[i][j].rgbtBlue = (int) round(
                    (copy[i][j].rgbtBlue + copy[i + 1][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                     copy[i][j + 1].rgbtBlue + copy[i][j - 1].rgbtBlue +
                     copy[i + 1][j - 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue +
                     copy[i - 1][j - 1].rgbtBlue + copy[i - 1][j + 1].rgbtBlue) /
                    9.0);
                image[i][j].rgbtRed = (int) round(
                    (copy[i][j].rgbtRed + copy[i + 1][j].rgbtRed + copy[i - 1][j].rgbtRed +
                     copy[i][j + 1].rgbtRed + copy[i][j - 1].rgbtRed + copy[i + 1][j - 1].rgbtRed +
                     copy[i + 1][j + 1].rgbtRed + copy[i - 1][j - 1].rgbtRed +
                     copy[i - 1][j + 1].rgbtRed) /
                    9.0);
                continue;
            }
            if (i == 0 && (j < width - 1 && j > 0))
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i + 1][j].rgbtGreen +
                                 copy[i][j + 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen +
                                 copy[i][j - 1].rgbtGreen + copy[i + 1][j - 1].rgbtGreen) /
                                6.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i + 1][j].rgbtBlue +
                                 copy[i][j + 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue +
                                 copy[i][j - 1].rgbtBlue + copy[i + 1][j - 1].rgbtBlue) /
                                6.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i + 1][j].rgbtRed +
                                 copy[i][j + 1].rgbtRed + copy[i + 1][j + 1].rgbtRed +
                                 copy[i][j - 1].rgbtRed + copy[i + 1][j - 1].rgbtRed) /
                                6.0);
                continue;
            }
            if (j == 0 && (i < height - 1 && i > 0))
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i + 1][j].rgbtGreen +
                                 copy[i][j + 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen +
                                 copy[i - 1][j].rgbtGreen + copy[i - 1][j + 1].rgbtGreen) /
                                6.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i + 1][j].rgbtBlue +
                                 copy[i][j + 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue +
                                 copy[i - 1][j].rgbtBlue + copy[i - 1][j + 1].rgbtBlue) /
                                6.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i + 1][j].rgbtRed +
                                 copy[i][j + 1].rgbtRed + copy[i + 1][j + 1].rgbtRed +
                                 copy[i - 1][j].rgbtRed + copy[i - 1][j + 1].rgbtRed) /
                                6.0);
                continue;
            }
            if (i == height - 1 && (j > 0 && j < width - 1))
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                                 copy[i][j - 1].rgbtGreen + copy[i - 1][j - 1].rgbtGreen +
                                 copy[i][j + 1].rgbtGreen + copy[i - 1][j + 1].rgbtGreen) /
                                6.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                                 copy[i][j - 1].rgbtBlue + copy[i - 1][j - 1].rgbtBlue +
                                 copy[i][j + 1].rgbtBlue + copy[i - 1][j + 1].rgbtBlue) /
                                6.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                                 copy[i][j - 1].rgbtRed + copy[i - 1][j - 1].rgbtRed +
                                 copy[i][j + 1].rgbtRed + copy[i - 1][j + 1].rgbtRed) /
                                6.0);
                continue;
            }
            if (j == width - 1 && (i > 0 && i < height - 1))
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i + 1][j - 1].rgbtGreen +
                                 copy[i][j - 1].rgbtGreen + copy[i - 1][j - 1].rgbtGreen +
                                 copy[i - 1][j].rgbtGreen + copy[i + 1][j].rgbtGreen) /
                                6.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i + 1][j - 1].rgbtBlue +
                                 copy[i][j - 1].rgbtBlue + copy[i - 1][j - 1].rgbtBlue +
                                 copy[i - 1][j].rgbtBlue + copy[i + 1][j].rgbtBlue) /
                                6.0);
                image[i][j].rgbtRed = (int) round(
                    (copy[i][j].rgbtRed + copy[i + 1][j - 1].rgbtRed + copy[i][j - 1].rgbtRed +
                     copy[i - 1][j - 1].rgbtRed + copy[i - 1][j].rgbtRed + copy[i + 1][j].rgbtRed) /
                    6.0);
                continue;
            }
            if (i == 0 && j == width - 1)
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i + 1][j].rgbtGreen +
                                 copy[i][j - 1].rgbtGreen + copy[i + 1][j - 1].rgbtGreen) /
                                4.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i + 1][j].rgbtBlue +
                                 copy[i][j - 1].rgbtBlue + copy[i + 1][j - 1].rgbtBlue) /
                                4.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i + 1][j].rgbtRed +
                                 copy[i][j - 1].rgbtRed + copy[i + 1][j - 1].rgbtRed) /
                                4.0);
                continue;
            }
            if (i == height - 1 && j == 0)
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                                 copy[i - 1][j + 1].rgbtGreen + copy[i][j + 1].rgbtGreen) /
                                4.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                                 copy[i - 1][j + 1].rgbtBlue + copy[i][j + 1].rgbtBlue) /
                                4.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                                 copy[i - 1][j + 1].rgbtRed + copy[i][j + 1].rgbtRed) /
                                4.0);
                continue;
            }
            if (i == 0 && j == 0)
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i + 1][j].rgbtGreen +
                                 copy[i][j + 1].rgbtGreen + copy[i + 1][j + 1].rgbtGreen) /
                                4.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i + 1][j].rgbtBlue +
                                 copy[i][j + 1].rgbtBlue + copy[i + 1][j + 1].rgbtBlue) /
                                4.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i + 1][j].rgbtRed +
                                 copy[i][j + 1].rgbtRed + copy[i + 1][j + 1].rgbtRed) /
                                4.0);
                continue;
            }
            if (i == height - 1 && j == width - 1)
            {
                image[i][j].rgbtGreen =
                    (int) round((copy[i][j].rgbtGreen + copy[i - 1][j].rgbtGreen +
                                 copy[i][j - 1].rgbtGreen + copy[i - 1][j - 1].rgbtGreen) /
                                4.0);
                image[i][j].rgbtBlue =
                    (int) round((copy[i][j].rgbtBlue + copy[i - 1][j].rgbtBlue +
                                 copy[i][j - 1].rgbtBlue + copy[i - 1][j - 1].rgbtBlue) /
                                4.0);
                image[i][j].rgbtRed =
                    (int) round((copy[i][j].rgbtRed + copy[i - 1][j].rgbtRed +
                                 copy[i][j - 1].rgbtRed + copy[i - 1][j - 1].rgbtRed) /
                                4.0);
            }
        }
    }
    return;
}

// Function to find the lesser of two numbers
int lesserOf(int value1, int value2)
{
    return value1 < value2 ? value1 : value2;
}
