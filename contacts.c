#include<stdio.h>
#include<cs50.h>

int main(void)
{
    string first_name = get_string("Enter your name: ");
    int age = get_int("Enter your age: ");
    string phone_number = get_string("Enter your phone number: ");

    printf("First name : %s\n", first_name);
    printf("Last name : %i\n", age);
    printf("Phone number : %s\n", phone_number);
}
