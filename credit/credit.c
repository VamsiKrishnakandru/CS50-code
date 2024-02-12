#include <cs50.h>
#include <stdio.h>

int validate(long number);
void cardCompany(long number, int digitCount);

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
    int digitCount = validate(number);
    if (digitCount == 0)
    {
        printf("INVALID\n");
    }
    else
    {
        cardCompany(number, digitCount);
    }
}

int validate(long number)
{
    // Using Luhn's Algorithm
    long i = 1;
    int sum = 0, k = 1;
    while (i <= number)
    {
        if (k % 2 == 0)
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
        else
        {
            sum = sum + ((number / i) % 10);
        }

        i = i * 10;
        k++;
    }
    if (sum % 10 == 0)
    {
        return k-1;
    }
    else
    {
        return 0;
    }
}

void cardCompany(long number, int digitCount)
{
    // To find the company that the card belongs to
    printf("%i\n", digitCount);
    int firstTwoDigits = 0;
    for (int i = 0; i < digitCount; i++)
    {
        firstTwoDigits = firstTwoDigits * 10;
    }
    firstTwoDigits = (number / firstTwoDigits) * 10 + (number / (firstTwoDigits / 10)) % 10;
    printf("%i\n", firstTwoDigits);
}
