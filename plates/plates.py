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
            numstring = str()
            for i in range(1, len(s)):
                if s[i - 1].isdigit() and s[i].isalpha():
                    return False
                elif s[i].isdigit():
                    numstring += s[i]
            if numstring[0] == "0":
                return False
        return True
    else:
        return False





main()
