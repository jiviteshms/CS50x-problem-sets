#include <cs50.h>
#include <stdbool.h>
#include <stdio.h>

bool checksum(long n);
bool amex(long n);
bool mastercard(long n);
bool visa(long n);

int sumofdigits(int n);
int noofdigits(long n);

int main(void)
{
    long x;
    x = get_long("number: ");
    if (checksum(x) == false)
    {
        printf("INVALID\n");
    }

    else if (amex(x) == true && noofdigits(x) == 15)
    {
        printf("AMEX\n");
    }

    else if (mastercard(x) == true && noofdigits(x) == 16)
    {
        printf("MASTERCARD\n");
    }

    else if (visa(x) == true && (noofdigits(x) == 16 || noofdigits(x) == 13))
    {
        printf("VISA\n");
    }

    else
    {
        printf("INVALID\n");
    }
}

bool checksum(long n)
{
    int x = 0;
    long tempn = n;
    while (tempn != 0)
    {
        x += tempn % 10;
        tempn /= 100;
    }

    int y = 0;
    long tempn2 = n / 10;
    while (tempn2 != 0)
    {
        y += sumofdigits((tempn2 % 10) * 2);
        tempn2 /= 100;
    }

    int tot = x + y;
    if (tot % 10 == 0)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool amex(long n)
{
    do
    {
        n /= 10;
    }
    while (n / 100 != 0);

    if (n == 34 || n == 37)
    {
        return true;
    }

    else
    {
        return false;
    }
}

bool mastercard(long n)
{
    do
    {
        n /= 10;
    }
    while (n / 100 != 0);

    if (n == 51 || n == 52 || n == 53 || n == 54 || n == 55)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool visa(long n)
{
    do
    {
        n /= 10;
    }
    while (n / 10 != 0);

    if (n == 4)
    {
        return true;
    }
    else
    {
        return false;
    }
}

int sumofdigits(int n)
{
    int x = 0;
    while (n != 0)
    {
        x += n % 10;
        n /= 10;
    }
    return x;
}

int noofdigits(long n)
{
    int x = 0;
    while (n != 0)
    {
        n /= 10;
        x++;
    }
    return x;
}
