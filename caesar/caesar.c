#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>

/*
Function prototype for only_digits.
Checks if a string contains only digits (0-9).
*/
bool only_digits(string s);

/*
Function prototype for rotate.
Rotates a character by key positions.
Uppercase and lowercase letters are preserved.
Non-alphabetic characters are returned unchanged.
*/
char rotate(char c, int key);

/*
Main function: handles command-line arguments, prompts user for plaintext,
and prints the corresponding ciphertext using Caesar cipher.
*/
int main(int argc, string argv[])
{
    /* Ensure program is run with exactly one command-line argument */
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    /* Check that the command-line argument consists only of digits */
    if (!only_digits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    /* Convert the command-line argument (string) to an integer key */
    int key = atoi(argv[1]);

    /* Prompt the user for plaintext */
    string plaintext = get_string("plaintext:  ");

    /* Print the ciphertext prefix */
    printf("ciphertext: ");

    /* Iterate over each character in the plaintext and rotate if letter */
    for (int i = 0, n = strlen(plaintext); i < n; i++)
    {
        char c = rotate(plaintext[i], key);
        printf("%c", c);
    }

    /* Print a newline at the end */
    printf("\n");

    return 0;
}

/*
Function only_digits: returns true if string contains only decimal digits.
*/
bool only_digits(string s)
{
    for (int i = 0, n = strlen(s); i < n; i++)
    {
        if (!isdigit(s[i]))
        {
            return false;
        }
    }
    return true;
}

/*
Function rotate: rotates a character by key positions.
Preserves uppercase and lowercase letters.
Non-alphabetic characters are unchanged.
*/
char rotate(char c, int key)
{
    if (isupper(c))
    {
        /* Rotate uppercase letters with wraparound using modulo 26 */
        return ((c - 'A' + key) % 26) + 'A';
    }
    else if (islower(c))
    {
        /* Rotate lowercase letters with wraparound using modulo 26 */
        return ((c - 'a' + key) % 26) + 'a';
    }
    else
    {
        /* Non-alphabetic characters are unchanged */
        return c;
    }
}
