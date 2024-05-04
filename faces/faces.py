# replaces the text with emojis
def convert(text):
    return text.replace(":)", "🙂").replace(":(", "🙁")

def main():
    # Prompt the user to enter a sentance
    userinput = input("Type here: ")
    print(convert(userinput))

main()

