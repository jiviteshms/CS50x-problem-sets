import csv
import sys


def main():

    # TODO: Check for command-line usage
    if len(sys.argv) != 3:
        return

    # TODO: Read database file into a variable
    database = []
    with open(sys.argv[1], "r") as dbase:
        csvreader1 = csv.DictReader(dbase)
        for row in csvreader1:
            database.append(row)  # now entire  database is in database list

    # TODO: Read DNA sequence file into a variable
    with open(sys.argv[2], "r") as f:
        sequence = f.read()

    # TODO: Find longest match of each STR in DNA sequence
    strname = list(database[0].keys())[1:]
    # now we have all strs stored in list str

    strlongest = []
    for i in strname:
        strlongest.append(str(longest_match(sequence, i)))
    # now strlongest contains longest match of each str

    # TODO: Check database for matching profiles
    for i in database:
        temp = []
        for j in strname:
            temp.append(i[j])

        if temp == strlongest:
            print(i['name'])
            return

    else:
        print("No match")


def longest_match(sequence, subsequence):
    """Returns length of longest run of subsequence in sequence."""

    # Initialize variables
    longest_run = 0
    subsequence_length = len(subsequence)
    sequence_length = len(sequence)

    # Check each character in sequence for most consecutive runs of subsequence
    for i in range(sequence_length):

        # Initialize count of consecutive runs
        count = 0

        # Check for a subsequence match in a "substring" (a subset of characters) within sequence
        # If a match, move substring to next potential match in sequence
        # Continue moving substring and checking for matches until out of consecutive matches
        while True:

            # Adjust substring start and end
            start = i + count * subsequence_length
            end = start + subsequence_length

            # If there is a match in the substring
            if sequence[start:end] == subsequence:
                count += 1

            # If there is no match in the substring
            else:
                break

        # Update most consecutive matches found
        longest_run = max(longest_run, count)

    # After checking for runs at each character in seqeuence, return longest run found
    return longest_run


main()
