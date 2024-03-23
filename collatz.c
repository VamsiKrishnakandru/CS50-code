#include <cs50.h>
#include <stdio.h>

int collatz(int n);

int main(void)
{
    int number = get_int("Number: ");
    collatz(number);
}

int collatz(int n)
{
    if (n == 1)
    {
        return;
    }
    if (n%2 == 0) {
        collatz(n/2);
    } else {
        collatz(3*n+1);
    }
}
