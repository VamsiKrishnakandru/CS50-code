# Ask the question to the user
answer = input("What is the Answer to the Great Question of Life, the Universe, and Everything? ")
if answer == "42" or answer.tolower() == "forty-two" or answer.tolower() == "forty two":
    print("Yes")
else:
    print("No")
