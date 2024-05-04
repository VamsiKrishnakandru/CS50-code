# Prompt the user for camelCase input
camel_case = input("camelCase: ")

# Output the snake_case equivalent
print("snake_case: ", end="")

# Code to convert camelCase to snake_case
for charactor in camel_case:
    if charactor.isupper():
        print("_" + charactor.lower(), end="")
    else:
        print(charactor, end="")

print("")
