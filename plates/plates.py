def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):
    if s.isalum() or s.isaplha():
        for character in s[0:2]:
            if character.isalpha() == False:
                return False
        if len(s) < 2 or len(s) > 6:
            return False
        for character in s:
            if int(character) in range(0, 9):
    else:
        return False





main()
