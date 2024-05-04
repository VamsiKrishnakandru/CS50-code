# Ask the question to the user
answer = input("Greeting: ")

# Check the answer
if answer.strip() == "42" or answer.lower().strip() == "forty-two" or answer.lower().strip() == "forty two":
    print("Yes")
else:
    print("No")
