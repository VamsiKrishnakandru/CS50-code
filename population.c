#include<stdio.h>
#include<cs50.h>

int main(void)
{
    int initial_population = get_int("What is the initial population?");

    int final_population;
    do
    {
        final_population = get_int("What is the final population?");
    }
    while(final_population < initial_population)

    int year_count = 0;

    while(initial_population < final_population)
    {
        initial_population = initial_population + initial_population/3 - initial_population/4;
        year_count++;
    }

    printf("Number of years to reach final population: %d", year_count);
}