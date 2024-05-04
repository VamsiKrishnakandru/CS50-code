def main():
    plate = input("Plate: ")
    if is_valid(plate):
        print("Valid")
    else:
        print("Invalid")


def is_valid(s):
    if s.isalnum():
        for character in s[0:2]:
            if character.isalpha() == False:
                return False
        if len(s) < 2 or len(s) > 6:
            return False
        numstring = "2"
        for i in range(1, len(s)):
            if s[i - 1].isdigit() and s[i].isalpha():
                return False
            elif s[i].isdigit():
                numstring += s[i]
        if len(numstring) > 1 and numstring[1] == "0":
            return False
        return True
    else:
        return False





main()
