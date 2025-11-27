#include <cs50.h>
#include <stdio.h>

void pyramid(int n);
int main()
{
    int r;
    do
    {
        r = get_int("enter no.of rows ");
    }
    while (r < 1 || r > 8);

    pyramid(r);
}

void pyramid(int n)
{
    for (int i = 0; i < n; i++) // no.of rows in pyramid
    {
        for (int j = 0; j < n - i - 1; j++) // printing spaces
        {
            printf(" ");
        }

        for (int k = 0; k < i + 1; k++)
        {
            printf("#");
        }

        for (int l = 0; l < 2; l++)
        {
            printf(" ");
        }

        for (int k = 0; k < i + 1; k++)
        {
            printf("#");
        }

        printf("\n");
    }
}
