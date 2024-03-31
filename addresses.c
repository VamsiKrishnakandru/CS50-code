#include <stdio.h>

int main(void)
{
    char *s = "HI!";
    printf("%s\n", s);
    printf("%c\n", s);
    printf("%s\n", s+1);
    printf("%s\n", s+2);
    printf("%p\n", &s[0]);
    printf("%c\n", s[0]);
}
