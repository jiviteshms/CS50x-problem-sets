#include <cs50.h>
#include <stdio.h>

// printing hello name by taking input

int main()
{
    string name = get_string("what's your name? ");
    printf("hello, %s\n", name);
}
