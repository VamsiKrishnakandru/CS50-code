#include <cs50.h>
#include <stdio.h>

int validation(int cents, int denomination);

int main(void)
{
    // Prompt the user for credit card number
    long number;
    do
    {
        number = get_long("Number: ");
    }
    while (number < 0 || number > 9999999999999999);
}

int validation(int cents, int denomination)
{
    // Calculate how many coins you should give customer
    int coins = 0;
    while (cents >= denomination)
    {
        coins++;
        cents = cents - denomination;
    }
    return coins;
}
