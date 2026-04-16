# Experiment 8 - Transliteration using NLTK + Indic tools

import nltk
from indic_transliteration import sanscript
from indic_transliteration.sanscript import transliterate

# Input (Manglish)
word = input("Enter Malayalam word in English (example: namaskaram): ").lower()

# Step 1: English → Malayalam
malayalam_word = transliterate(word, sanscript.ITRANS, sanscript.MALAYALAM)

# Step 2: Malayalam → Tamil
tamil_word = transliterate(malayalam_word, sanscript.MALAYALAM, sanscript.TAMIL)

# Output
print("Malayalam:", malayalam_word)
print("Tamil:", tamil_word)