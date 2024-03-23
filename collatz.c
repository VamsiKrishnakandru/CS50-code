#include <cs50.h>
#include <stdio.h>

int collatz(int n);

int main(void)
{
    int number = get_int("Number: ");
    printf("%i", collatz(number));
}

int collatz(int n)
{
    int steps = 0;
    if (n == 1)
    {
        return steps;
    }
    else
    {
        if (n % 2 == 0)
        {
            steps++;
            collatz(n / 2);
        }
        else
        {
            steps++;
            collatz(3 * n + 1);
        }
    }
}
