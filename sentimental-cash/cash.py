from cs50 import get_float

cash = -1.0

while cash < 0:
    cash = get_float("Change: ")

# Calculating quarters
quarters = int((cash * 100) / 25)
# Calculating dimes
dimes = int(((cash * 100) % 25) / 10)
# Calculating nickels
nickels = int((((cash * 100) % 25) % 10) / 5)
# Calculating pennies
pennies = int(((((cash * 100) % 25) % 10) % 5) / 1)

# Printing final count
print(str(quarters + dimes + nickels + pennies))
