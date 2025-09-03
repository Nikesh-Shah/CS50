#include <cs50.h>   // for get_long
#include <stdio.h>  // for printf
#include <math.h>   // for pow()

int main(void)
{
    // Prompt the user for their credit card number
    long card_number = get_long("Number: ");

    // Variables for Luhn's Algorithm
    int sum1 = 0;   // sum of digits multiplied by 2
    int sum2 = 0;   // sum of digits not multiplied
    int digit;      // current digit
    int count = 0;  // position counter
    long n = card_number;

    // Loop over each digit of the card number
    while (n > 0)
    {
        digit = n % 10; // get last digit

        if (count % 2 == 0) // digits not multiplied by 2 (starting from last)
        {
            sum2 += digit;
        }
        else // every other digit multiplied by 2
        {
            int prod = digit * 2;
            sum1 += (prod / 10) + (prod % 10); // sum digits of product
        }

        n /= 10;  // remove last digit
        count++;
    }

    // Total sum for Luhn's Algorithm
    int total = sum1 + sum2;

    // If total modulo 10 is not 0, card is invalid
    if (total % 10 != 0)
    {
        printf("INVALID\n");
        return 0;
    }

    // Determine card length and first digits
    long start = card_number;
    int length = 0;

    while (start >= 10)
    {
        start /= 10; // remove last digit until one or two digits remain
        length++;
    }
    length++; // total digits

    int first_two = card_number / pow(10, length - 2); // first two digits
    int first_one = card_number / pow(10, length - 1); // first digit

    // Check card type based on length and starting digits
    if ((length == 15) && (first_two == 34 || first_two == 37))
    {
        printf("AMEX\n");
    }
    else if ((length == 16) && (first_two >= 51 && first_two <= 55))
    {
        printf("MASTERCARD\n");
    }
    else if ((length == 13 || length == 16) && (first_one == 4))
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
    }
}
