from cs50 import get_string

# Get the input from the user
text = get_string("Text: ")

# Get the count of letters in string


def count_letters(text):
    return len([char for char in text if char.isalpha()])

# Get the count of words in string


def count_words(text):
    return len(text.split())

# Get the count of sentences in string


def count_sentences(text):
    sentence_endings = ['.', '!', '?']
    return sum(text.count(end) for end in sentence_endings)


letters = count_letters(text)
words = count_words(text)
sentences = count_sentences(text)

# Calculate the Coleman-Liau index using the calculated count of letter, words and sentences
index = round((0.0588 * (letters / words) * 100) - (0.296 * (sentences / words) * 100) - 15.8)


# Decide the grade based on given count
if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print("Grade", index)
