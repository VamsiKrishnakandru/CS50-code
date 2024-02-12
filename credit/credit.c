#include <cs50.h>
#include <stdio.h>

void validate(long number);

int main(void)
{
    // Prompt the user for credit card number
    long number;
    do
    {
        number = get_long("Number: ");
    }
    while (number < 0);

    // Validate the number using Luhn's Algorithm
    validate(number);
}

void validate(long number)
{
    // Using Luhn's Algorithm
    long i = 1;
    int sum = 0;
    while (i < number)
    {
        if (i % 100 == 0)
        {
            int product = 2 * ((number / i) % 10);
            if (product > 9)
            {
                sum = sum + (product % 10) + 1;
            }
            else
            {
                sum = sum + product;
            }
        }

        i = i * 100;
    }
    printf("%i\n", sum);
}
