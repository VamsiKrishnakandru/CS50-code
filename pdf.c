#include <cs50.h>
#include <stdio.h>
#include <stdint.h>

int main(int argc, string argv[])
{
    string filename = argv[1];
    FILE *f = fopen(filename, "r");
    uint8_t buffer[10];
    int blocks_read = fread(buffer, 1, 4, f);

    for (int i = 0; i < 10; i++)
    {
        printf("%i\n", buffer[i]);
    }
    printf("No. of blocks read: %i\n", blocks_read);
    fclose(f);
}
