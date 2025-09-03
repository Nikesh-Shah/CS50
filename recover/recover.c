#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // Check for correct usage
    if (argc != 2)
    {
        printf("Usage: ./recover FILE\n");
        return 1;
    }

    // Open memory card
    FILE *card = fopen(argv[1], "r");
    if (!card)
    {
        printf("Could not open file.\n");
        return 1;
    }

    // Buffer for 512 bytes
    uint8_t buffer[512];

    FILE *img = NULL;   // current JPEG file pointer
    int file_count = 0; // JPEG counter
    char filename[8];   // space for "###.jpg"

    while (fread(buffer, 1, 512, card) == 512)
    {
        // Check if buffer has JPEG signature
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            (buffer[3] & 0xf0) == 0xe0)
        {
            // Close previous JPEG if open
            if (img != NULL)
            {
                fclose(img);
            }

            // Open new JPEG
            sprintf(filename, "%03d.jpg", file_count);
            img = fopen(filename, "w");
            if (!img)
            {
                printf("Could not create output file.\n");
                fclose(card);
                return 1;
            }

            file_count++;
        }

        // Write to current JPEG if one is open
        if (img != NULL)
        {
            fwrite(buffer, 1, 512, img);
        }
    }

    // Close any remaining files
    if (img != NULL)
    {
        fclose(img);
    }

    fclose(card);

    return 0;
}
