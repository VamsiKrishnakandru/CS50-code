from cs50 import get_string

answer = get_string("What's your name? ")
answer2 = input("What's your name? ").strip().title() 
print("hello, " + answer)
print("hello,", answer)
print(f"hello, {answer2}")
