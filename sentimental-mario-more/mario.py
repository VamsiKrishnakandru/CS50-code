from cs50 import get_int

height = 0

while height < 2 or height > 9:
    height = get_int("Height: ") + 1


for i in range(1, height, 1):
    print(" " * (height - i - 1) + "#" * i + "  " + "#" * i)
