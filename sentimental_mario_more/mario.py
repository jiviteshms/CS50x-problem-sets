import cs50


def main():

    height = 100
    while height > 8 or height < 1:
        height = cs50.get_int("Height: ")

    pyramid(height)


def pyramid(n):

    for i in range(n):
        for j in range(n-i-1):
            print(" ", end="")

        for k in range(i+1):
            print("#", end="")

        print("  ", end="")

        for l in range(i+1):
            print("#", end="")

        print()


main()
