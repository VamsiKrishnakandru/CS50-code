# Initializing the cost of one coke
coke_amount = 50
user_input = 0
total_user_amount = 0

# Start another loop to check for user input crosses the coke_amount
while total_user_amount < coke_amount:

    # Initialize the user_input to 0
    user_input = 0

    # Start another loop to continously prompt the user to enter correct denomiation of the coin
    while user_input != 5 and user_input != 10 and user_input != 25:
        user_input = int(input("Insert Coin: "))
        print(f"Amount Due: {coke_amount - total_user_amount}")

    # Add the user_input to total_user_amount
    total_user_amount += user_input

    # Print the Amount Due
    if coke_amount > total_user_amount:
        print(f"Amount Due: {coke_amount - total_user_amount}")

# Print the Changed Owed
print(f"Change Owed: {total_user_amount - coke_amount}")

