#include <cs50.h>  // for get_int
#include <stdio.h> // for printf

int main(void)
{
    int height;

    // Prompt user for a height until they give a valid number between 1 and 8
    do
    {
        height = get_int("Height: ");
    }
    while (height < 1 || height > 8);

    // Loop over each row
    for (int i = 1; i <= height; i++)
    {
        // Print spaces first
        for (int j = 0; j < height - i; j++)
        {
            printf(" ");
        }

        // Print hashes
        for (int k = 0; k < i; k++)
        {
            printf("#");
        }

        // Move to the next line
        printf("\n");
    }
}
