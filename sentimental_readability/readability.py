from cs50 import get_string


def noofwords(s):

    return len(s.split())


def avgS(s):
    period = 0

    for i in s:
        if i in ".!?":
            period += 1

    return (period / noofwords(s)) * 100


def avgL(s):
    letters = 0

    for i in s:
        if i.isalpha():
            letters += 1

    return (letters / noofwords(s)) * 100


def main():
    s = get_string("Text: ")
    x = 0.0588 * avgL(s) - 0.296 * avgS(s) - 15.8

    if x < 1:
        print("Before Grade 1")
    elif x > 16:
        print("Grade 16+")
    else:
        print(f"Grade {round(x)}")


main()
