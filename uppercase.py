before = input("Before: ")
print("After: ", end="")
for c in before:
    print(c.upper(), end="")
print()

before2 = input("Before2: ")
print("After2: ", end="")
print(before2.upper())

before3 = input("Before3: ")
print(f"After3: {before3.upper()}")
