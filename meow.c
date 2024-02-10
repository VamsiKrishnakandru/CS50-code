#include <stdio.h>

void meow(int count);

int main(void)
{
    meow(9);
}

void meow(int count)
{
    for (int i = 0; i < count; i++)
    {
        printf("meow\n");
    }
}