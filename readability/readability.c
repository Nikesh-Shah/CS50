#include <cs50.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <math.h>
/*
This program calculates the readability grade of a text
using the Coleman-Liau index. It counts letters, words,
and sentences, then computes the index to determine the
approximate U.S. grade level needed to understand the text.
*/
int main(void)
{
    /* Prompt the user for input text */
    string text = get_string("Text: ");

    /* Initialize counters for letters, words, and sentences */
    int letters = 0;
    int words = 1;      // Start at 1 since first word isn't preceded by space
    int sentences = 0;

    /* Iterate over each character to count letters, words, and sentences */
    for (int i = 0, n = strlen(text); i < n; i++)
    {
        char c = text[i];

        /* Count alphabetic letters */
        if (isalpha(c))
        {
            letters++;
        }
        /* Count words by spaces */
        else if (c == ' ')
        {
            words++;
        }
        /* Count sentences by '.', '!', or '?' */
        else if (c == '.' || c == '!' || c == '?')
        {
            sentences++;
        }
    }

    /* Calculate average letters and sentences per 100 words */
    float L = (letters / (float) words) * 100;
    float S = (sentences / (float) words) * 100;

    /* Compute the Coleman-Liau index and round to nearest integer */
    int grade = round(0.0588 * L - 0.296 * S - 15.8);

    /* Print the corresponding grade level */
    if (grade < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (grade >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", grade);
    }
}
