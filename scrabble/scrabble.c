#include <cs50.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
POINTS array stores the value of each letter in Scrabble.
Index 0 corresponds to 'A', 1 to 'B', ..., 25 to 'Z'.
*/
int POINTS[] = {
    1, 3, 3, 2, 1, 4, 2, 4, 1, 8,
    5, 1, 3, 1, 1, 3, 10, 1, 1, 1,
    1, 4, 4, 8, 4, 10
};

/*
compute_score function calculates the Scrabble score of a given word.
It iterates over each character of the word, converts it to uppercase,
and adds its corresponding point value to the total score.
Non-alphabetic characters are ignored.
*/
int compute_score(string word)
{
    int score = 0;

    /* Loop over each character of the word */
    for (int i = 0, n = strlen(word); i < n; i++)
    {
        char c = toupper(word[i]);

        /* If character is A-Z, add corresponding point to score */
        if (c >= 'A' && c <= 'Z')
        {
            score += POINTS[c - 'A'];
        }
    }

    /* Return total score */
    return score;
}

/*
main function prompts Player 1 and Player 2 for their words,
computes each word's score using compute_score,
and prints the winner or "Tie!" if scores are equal.
*/
int main(void)
{
    /* Prompt Player 1 for a word */
    string word1 = get_string("Player 1: ");

    /* Prompt Player 2 for a word */
    string word2 = get_string("Player 2: ");

    /* Compute scores for both words */
    int score1 = compute_score(word1);
    int score2 = compute_score(word2);

    /* Compare scores and print the result */
    if (score1 > score2)
    {
        printf("Player 1 wins!\n");
    }
    else if (score2 > score1)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}
