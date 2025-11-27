#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

// we need two string inputs
// we need to write a function that checks the winner

// prototype
int check(string s, string t);
int points(char c);

int main()
{
    string s1, s2;

    s1 = get_string("player 1: ");
    s2 = get_string("player 2: ");

    int n = check(s1, s2);

    // declaring winner
    if (n == 2)
    {
        printf("Player 2 wins!\n");
    }
    else if (n == 1)
    {
        printf("Player 1 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int check(string s, string t)
{
    int sum1 = 0;
    for (int i = 0; i < strlen(s); i++)
    {
        sum1 += points(tolower(s[i]));
    }

    int sum2 = 0;
    for (int j = 0; j < strlen(t); j++)
    {
        sum2 += points(tolower(t[j]));
    }

    // returning winner

    if (sum1 > sum2)
    {
        return 1;
    }
    else if (sum2 > sum1)
    {
        return 2;
    }
    else
    {
        return 0;
    }
}

int points(char c)
{
    // 1 for aeilnorstu
    if (c == 'a' || c == 'e' || c == 'i' || c == 'l' || c == 'n' || c == 'o' || c == 'r' ||
        c == 's' || c == 't' || c == 'u')
    {
        return 1;
    }
    // 2 for dg
    else if (c == 'd' || c == 'g')
    {
        return 2;
    }
    // 3 for bcmp
    else if (c == 'b' || c == 'c' || c == 'm' || c == 'p')
    {
        return 3;
    }
    // 4 for fhvwy
    else if (c == 'f' || c == 'h' || c == 'v' || c == 'w' || c == 'y')
    {
        return 4;
    }
    // 5 for k
    else if (c == 'k')
    {
        return 5;
    }
    // 8 for jx
    else if (c == 'j' || c == 'x')
    {
        return 8;
    }
    // 10 for qz
    else if (c == 'q' || c == 'z')
    {
        return 10;
    }
    else
    {
        return 0;
    }
}
