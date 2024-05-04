def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):
    for character in s[0:2]:
        if character.isalpha() == False:
            print("Invalid")



main()
