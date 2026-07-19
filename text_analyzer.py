import sys
import os
import re
from collections import Counter

if len(sys.argv) < 2:
    if sys.stdin.isatty():
        print("Usage: python text_analyzer.py <file>")
        sys.exit(1)
    text = sys.stdin.read()
else:
    path = sys.argv[1]
    if not os.path.exists(path):
        print(f"Error: {path} not found.")
        sys.exit(1)
    with open(path, 'r', encoding='utf-8', errors='ignore') as f:
        text = f.read()

# Stats
raw_chars = len(text)
no_space_chars = len(text.replace(" ", "").replace("\n", "").replace("\r", "").replace("\t", ""))
lines = text.count('\n') + (1 if text and not text.endswith('\n') else 0)

# Tokenize
words = re.findall(r"\b[a-zA-Z0-9'-]+\b", text)
w_cnt = len(words)

# Sentences
sentences = [s for s in re.split(r'[.!?]+(?=\s|$)', text) if s.strip()]
s_cnt = len(sentences) or (1 if w_cnt > 0 else 0)

avg_w_len = sum(len(w) for w in words) / w_cnt if w_cnt > 0 else 0
avg_s_len = w_cnt / s_cnt if s_cnt > 0 else 0

# Freqs
freqs = Counter(w.lower() for w in words).most_common(10)

print("-" * 40)
print("             TEXT STATS")
print("-" * 40)
print(f"Lines:             {lines}")
print(f"Words:             {w_cnt}")
print(f"Sentences:         {s_cnt}")
print(f"Chars (raw):       {raw_chars}")
print(f"Chars (no-space):  {no_space_chars}")
print(f"Avg Word Length:   {avg_w_len:.2f}")
print(f"Avg Sentence:      {avg_s_len:.2f} words")
print("-" * 40)
print("             TOP 10 WORDS")
print("-" * 40)
for i, (w, f) in enumerate(freqs, 1):
    print(f"{i:2}. {w:<15} : {f}")
print("-" * 40)
