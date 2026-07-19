# Text Analyzer CLI

A clean, minimal command-line utility to analyze text files or input streams. Includes both Python and C++ implementations.

## Features

- **Text Metrics:** Counts lines, words, sentences, raw characters, and non-space characters.
- **Averages:** Computes average word length and average sentence length.
- **Frequency Analysis:** Lists the top 10 most frequent words in the text.
- **Input Modes:** Supports reading directly from a text file or parsing piped input from standard input (`stdin`).

## Python Implementation

### Usage

Run the script by providing a path to a file:

```bash
python text_analyzer.py sample.txt
```

Or pipe text directly to it:

```bash
echo "Hello world! Hello text analyzer." | python text_analyzer.py
```

---

## C++ Implementation

### Compilation

Compile the C++ source code with any standard C++ compiler (C++17 or later):

```bash
g++ -O3 main.cpp -o text_analyzer
```

### Usage

Run the compiled executable with a file path:

```bash
./text_analyzer sample.txt
```

Or pipe input:

```bash
echo "Testing the analyzer." | ./text_analyzer
```
