# Ask the question to the user
answer = input("Greeting: ")

# Check the answer
if answer.lower().strip().startswith("hello"):
    print("$0")
elif answer.lower().strip().startswith("h"):
    print("$20")
else:
    print("$100")
