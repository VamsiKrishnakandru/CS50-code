#include <cs50.h>
#include <stdio.h>

int calculate_quarters(int cents, int denomination);

int main(void)
{
    // Prompt the user for change owed, in cents
    int cents;
    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    // Calculate how many quarters you should give customer
    int quarters = calculate(cents, 25);

    // Subtract the value of those quarters from cents
    cents = cents - (quarters * 25);

    // Calculate how many dimes you should give customer
    int dimes = calculate(cents, 10);

    // Subtract the value of those dimes from remaining cents
    cents = cents - (dimes * 10);

    // Calculate how many nickels you should give customer
    int nickels = calculate(cents, 10);

    // Subtract the value of those nickels from remaining cents
    cents = cents - (nickels * 10);

    // Calculate how many pennies you should give customer
    int pennies = calculate(cents, 10);

    // Subtract the value of those pennies from remaining cents
    cents = cents - (pennies * 10);

    // Sum the number of quarters, dimes, nickels, and pennies used
    // Print that sum
}

int calculate(int cents, int denomination)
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
