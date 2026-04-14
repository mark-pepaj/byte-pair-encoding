import os
from minbpe import BasicTokenizer, RegexTokenizer

# read a text file
text = open("recipes.txt", 'r', encoding="utf-8").read()

print(len(text))
# create a directory for models
os.makedirs("models", exist_ok=True)

special_tokens = {
    '<SOS>': 100257,
    '<EOS>': 100258,
    '<PROMPT>': 100259,
    '</PROMPT>': 100260,
    '<TITLE>': 100261,
    '</TITLE>': 100262,
    '<INGREDIENTS>': 100263,
    '</INGREDIENTS>': 100264,
    '<DIRECTIONS>': 100265,
    '</DIRECTIONS>': 100266,
    '<STEP>': 100267,
}


tokenizer = RegexTokenizer()
tokenizer.register_special_tokens(special_tokens)
tokenizer.train(text, 20000, verbose=False)
prefix = os.path.join("models", "regex")
tokenizer.save(prefix)

ids = tokenizer.encode(text, "all")
print(len(ids))
