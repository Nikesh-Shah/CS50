# readability.py

from cs50 import get_string

# Prompt user for text
text = get_string("Text: ")

# Count letters, words, sentences
letters = 0
words = 1   # start at 1 since last word won’t be followed by a space
sentences = 0

for char in text:
    if char.isalpha():
        letters += 1
    elif char.isspace():
        words += 1
    elif char in [".", "!", "?"]:
        sentences += 1

# Coleman-Liau index
L = letters / words * 100
S = sentences / words * 100
index = round(0.0588 * L - 0.296 * S - 15.8)

# Print grade level
if index < 1:
    print("Before Grade 1")
elif index >= 16:
    print("Grade 16+")
else:
    print(f"Grade {index}")
