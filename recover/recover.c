#include <stdio.h>
#include <stdlib.h>
#define IMAGEBLOCK 512

int main(int argc, char *argv[])
{
    // Accept a single command-line argument
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open the memory card
    FILE *card = fopen(argv[1], "r");
    if (card == NULL)
    {
        printf("Could not open %s.\n", argv[1]);
        return 4;
    }

    // Create a buffer for a block of data
    uint8_t buffer[IMAGEBLOCK];
    int fileCounter = 0;

    // While there's still data left to read from the memory card
    while (fread(buffer, 1, IMAGEBLOCK, card) == IMAGEBLOCK)
    {
        // Create JPEGs from the data
        if (fileCounter > 1)
        {
            char *filename = malloc(8 * sizeof(char));
            sprintf(filename, "%03i.jpg", fileCounter);
            FILE *img = fopen(filename, "w");
        }

        // If start of new JPEG
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // If first JPEG
            if (fileCounter == 0)
            {
                char *filename = malloc(8 * sizeof(char));
                sprintf(filename, "%03i.jpg", fileCounter);
                FILE *img = fopen(filename, "w");
                if (img == NULL)
                {
                    printf("Could not open %s.\n", filename);
                    return 4;
                }
                fwrite(buffer, 1, IMAGEBLOCK, img);
                fileCounter++;
                free(filename);
            }
            else
            {
                char *filename = malloc(8 * sizeof(char));
                sprintf(filename, "%03i.jpg", fileCounter - 1);
                fclose(filename);
                sprintf(filename, "%03i.jpg", fileCounter);
                FILE *img = fopen(filename, "w");
                if (img == NULL)
                {
                    printf("Could not open %s.\n", filename);
                    return 4;
                }
                fwrite(buffer, 1, IMAGEBLOCK, img);
                free(filename);
            }
        }
        else
        {
            if (fileCounter > 0)
            {
                fwrite(buffer, 1, IMAGEBLOCK, img);
            }
        }
    }
    fclose(card);

}
