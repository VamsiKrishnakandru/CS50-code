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

    // Create a buffer for a block of data
    uint8_t buffer[IMAGEBLOCK];

    // While there's still data left to read from the memory card
    while (fread(buffer, 1, IMAGEBLOCK, card) == IMAGEBLOCK)
    {
        // Create JPEGs from the data

    }
}
