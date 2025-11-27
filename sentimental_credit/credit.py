from cs50 import get_int


def noofdigits(n):
    x = 0
    while n != 0:
        n //= 10
        x += 1

    return x


def sumofdigits(n):
    x = 0

    while n != 0:
        x += n % 10
        n //= 10

    return x

def checksum(n):

    x = 0
    tempn = n

    while tempn != 0:
        x += tempn % 10
        tempn //= 100

    y = 0
    tempn2 = n // 10

    while tempn2 != 0:
        y += sumofdigits((tempn2 % 10) * 2)
        tempn2 //= 100

    tot = x + y
    if tot % 10 == 0:
        return True
    else:
        return False

def main():
    x = get_int("number: ")
    if checksum(x) == False:
        print("INVALID")

    elif amex(x) == True and noofdigits(x) == 15:
        print("AMEX")

    elif mastercard(x) == True and noofdigits(x) == 16:
        print("MASTERCARD")

    elif visa(x) == True and (noofdigits(x) in [13, 16]):
        print("VISA")

    else:
        print('INVALID')


def amex(n):
    while n//100 != 0:
        n //= 10

    if n in [34, 37]:
        return True
    else:
        return False


def mastercard(n):
    while n//100 != 0:
        n //= 10

    if n in [51, 52, 53, 54, 55]:
        return True
    else:
        return False


def visa(n):
    while n//10 != 0:
        n //= 10

    if n == 4:
        return True
    else:
        return False


main()
