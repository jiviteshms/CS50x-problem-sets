#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
    // seeing if the command line arguements are correct
    if (argc != 2)
    {
        printf("give correct cla");
        return 1;
    }

    FILE *card;
    card = fopen(argv[1], "r");
    if (card == 0) // if file opened properly
    {
        printf("file not opened");
        return 1;
    }

    uint8_t buffer[512];

    bool firstjpg = true; // for first jpg
    int filenumber = -1;  // for name of file
    char filename[8];     // to store name of file
    FILE *img;            // for file

    while (fread(buffer, 1, 512, card) == 512)
    {
        if (buffer[0] == 0xff && buffer[1] == 0xd8 && buffer[2] == 0xff &&
            ((buffer[3] & 0xf0) == 0xe0)) // if jpeg
        {

            if (firstjpg)
            {
                filenumber++;
                firstjpg = false;

                sprintf(filename, "%03i.jpg", filenumber);
                img = fopen(filename, "w");
                fwrite(buffer, 1, 512, img); // writing into new file
            }

            else // if not first jpg
            {
                fclose(img);

                filenumber++;
                sprintf(filename, "%03i.jpg", filenumber);
                img = fopen(filename, "w");
                fwrite(buffer, 1, 512, img);
            }
        }

        else // if it is not start of a jpg file; we have to write into opened jpg
        {
            if (!firstjpg)
            {
                fwrite(buffer, 1, 512, img);
            }
        }
    }

    fclose(img);
    fclose(card);
}
