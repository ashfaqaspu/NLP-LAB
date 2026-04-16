import nltk
from nltk import CFG
from nltk.parse import ChartParser, RecursiveDescentParser

# Grammar (same as yours)
grammar = CFG.fromstring("""
S -> NP VP
VP -> V NP | V NP PP
PP -> P NP
V -> "saw" | "ate" | "walked"
NP -> "Ravi" | "dog" | Det N | Det N PP
Det -> "a" | "an" | "the" | "my" | "his"
N -> "dog" | "cat" | "telescope" | "park" | "moon" | "house"
P -> "in" | "on" | "by" | "with" | "from"
""")
# Sentence (same)
sentence = "Ravi saw the moon with the telescope from his house".split()

# -------------------------------
# Bottom-Up Parsing (ChartParser)
# -------------------------------
print("Bottom-Up Parsing")

bottom_up_parser = ChartParser(grammar)
bottom_up_trees = []

for tree in bottom_up_parser.parse(sentence):
    print(tree)
    tree.pretty_print()
    bottom_up_trees.append(tree)

if bottom_up_trees:
    for tree in bottom_up_trees:
        tree.draw()


# -------------------------------
# Top-Down Parsing
# -------------------------------
print("\nTop-Down Parsing")

top_down_parser = RecursiveDescentParser(grammar)
top_down_trees = []

try:
    for tree in top_down_parser.parse(sentence):
        print(tree)
        tree.pretty_print()
        top_down_trees.append(tree)

except ValueError as e:
    print("Error in parsing:", e)

if top_down_trees:
    for tree in top_down_trees:
        tree.draw()