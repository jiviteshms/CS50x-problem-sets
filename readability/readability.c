#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

// we need to find no of letters
// no of words
// no of sentences

// prototypes
float avgL(string s);
float avgS(string s);
int noofwords(string s);

int main()
{
    string s = get_string("Text: ");

    float x = 0.0588 * avgL(s) - 0.296 * avgS(s) - 15.8;

    if (x < 1)
    {
        printf("Before Grade 1\n");
    }

    else if (x > 16)
    {
        printf("Grade 16+\n");
    }

    else
    {
        printf("Grade %d\n", (int) round(x));
    }
}

int noofwords(string s)
{
    int c = 0;
    int words = 0;

    for (int i = 0; s[i] != '\0'; i++)
    {
        if (isalpha(s[i]))
        {
            if (c == 1)
            {
                continue;
            }
            c++;
        }

        else if (isspace(s[i]) || s[i] == '.')
        {
            c++;
        }

        if (c == 2)
        {
            words++;
            c = 0;
        }
    }

    // bool inword = false;
    // int words = 0;

    // for (int i = 0; s[i] != '\0'; i++)
    // {
    //     if (isalpha(s[i]))
    //     {
    //         if (!inword)
    //         {
    //             words++;
    //             inword = true;
    //         }
    //     }
    //     else
    //     {
    //         inword = false;
    //     }
    // }

    return words;
}

float avgL(string s)
{
    int letters = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (isalpha(s[i]))
        {
            letters++;
        }
    }

    return (float) letters / noofwords(s) * 100;
}

float avgS(string s)
{
    int period = 0;
    for (int i = 0; s[i] != '\0'; i++)
    {
        if (s[i] == '.' || s[i] == '!' || s[i] == '?')
        {
            period++;
        }
    }

    return (float) period / noofwords(s) * 100;
}
