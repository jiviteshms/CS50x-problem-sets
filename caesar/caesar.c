#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// prototype
string rotate(int index, string plaintext);

// we need to accept a valid key from user, it should be only 1 command line arguement and should be
// integer

int main(int argc, string argv[])
{

    if (argc == 2)
    {

        for (int i = 0; argv[1][i] != '\0'; i++) // checking if every character in key is digit
        {
            if (!isdigit(argv[1][i]))
            {
                printf("Usage: ./caesar key\n");
                return 1;
            }
        }

        string ptext = get_string("plaintext:  ");
        string ctext = rotate(atoi(argv[1]), ptext);
        printf("ciphertext: %s\n", ctext);
        return 0;
    }

    else
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }
}

string rotate(int index, string plaintext)
{
    // char chararray[strlen(plaintext)]

    for (int i = 0; i < strlen(plaintext); i++)
    {
        if (isalpha(plaintext[i]))
        {
            if (isupper(plaintext[i]))
            {
                plaintext[i] = ((plaintext[i] - 65 + index) % 26) + 65;
            }

            else if (islower(plaintext[i]))
            {
                plaintext[i] = ((plaintext[i] - 97 + index) % 26) + 97;
            }
        }

        else
        {
            plaintext[i] = plaintext[i];
        }
    }

    return plaintext;
}
