# Prompt the user for the arithematic expression
x, y, z = input("Enter the arithematic expression: ").split(" ")

match y:
    case "+":
        print(f"float{int(x) + int(z)}")
    case "-":
        print(f"{int(x) - int(z)}")
    case "*":
        print(f"{int(x) * int(z)}")
    case "/":
        print(f"{int(x) / int(z)}")
