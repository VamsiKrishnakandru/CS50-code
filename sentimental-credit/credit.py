from cs50 import get_int
import re

cardNo = -1

# Prompt the user for credit card number
while cardNo < 0:
    cardNo = get_int("Number: ")


# Using Luhn's Algorithm
def validate(number):
    i = 1
    sum = 0
    k = 1
    while i <= number:
        if k % 2 == 0:
            product = 2 * (int(number / i) % 10)
            if product > 9:
                sum += (product % 10) + 1
            else:
                sum += product
        else:
            sum += (int(number / i) % 10)
        i *= 10
        k += 1
    if sum % 10 == 0:
        return (k - 1)
    else:
        return 0


# To find the company that the card belongs to
def cardCompany(cardNo, digitCount):
    card = str(cardNo)
    firstTwoDigits = int(re.search(r'[0-9]{2}', card).group())
    if digitCount == 15 and (firstTwoDigits == 34 or firstTwoDigits == 37):
        print("AMEX")
        return
    elif digitCount == 16 and (firstTwoDigits < 56 and firstTwoDigits > 50):
        print("MASTERCARD")
        return
    elif (digitCount == 13 or digitCount == 16) and (firstTwoDigits < 50 and firstTwoDigits > 39):
        print("VISA")
        return
    else:
        print("INVALID")


# Validate the number using Luhn's Algorithm
digitCount = validate(cardNo)

# Based on digitCount deside whether number is valid or not
if digitCount == 0:
    print(str(digitCount))
    print("INVALID")
else:
    cardCompany(cardNo, digitCount)
