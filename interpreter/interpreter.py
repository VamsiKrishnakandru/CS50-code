# Prompt the user for the arithematic expression
x, y, z = input("Enter the arithematic expression: ").split(" ")

# Performing the calculation based on the input y
match y:
    case "+":
        print(f"{float(int(x) + int(z))}")
    case "-":
        print(f"{float(int(x) - int(z))}")
    case "*":
        print(f"{float(int(x) * int(z))}")
    case "/":
        print(f"{float(int(x) / int(z))}")
