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

    //Validate the number using Luhn's Algorithm
    validate(number);
}

void validate(long number)
{
    //Using Luhn's Algorithm
    int coins = 0;
    while (cents >= denomination)
    {
        coins++;
        cents = cents - denomination;
    }
    return coins;
}
