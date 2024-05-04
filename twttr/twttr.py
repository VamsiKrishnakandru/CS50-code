# Prompt the user for input
user_input = input("Type here: ")

# Code to remove the vowels from the user input
for character in user_input:
    if character.lower() in ["a", "e", "i", "o", "u"]:
        character = ""
    print(character, end="")

print("")
