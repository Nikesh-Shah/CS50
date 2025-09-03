// Include standard input/output library for printf
#include <stdio.h>

// Include CS50 library for get_string
#include <cs50.h>

int main(void)
{
    // Ask the user for their name
    string name = get_string("What's your name? ");

    // Print a personalized greeting
    printf("hello, %s\n", name);

    return 0;
}
