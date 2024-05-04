def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):
    if s.isalnum() or s.isalpha():
        for character in s[0:2]:
            if character.isalpha() == False:
                return False
        if len(s) < 2 or len(s) > 6:
            return False
        if s.isalnum():
            if s[len(s) - 1].isalpha():
                return False
            for char in s:
                if char.
    else:
        return False





main()
