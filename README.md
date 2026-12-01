# C Programming Assignment: String Handling and Function Modularization

This repository contains the two programs for the post-class coding challenge.

## 1. Word Frequency Counter

**Source file:** `word_frequency/main.c`

- Reads a sentence and a target word.
- Uses the function `count_word_frequency()` to count complete-word matches.
- Matching is case-insensitive.
- Punctuation and spaces separate words, so `cat` does not match `catalog`.
- Uses standard C libraries only.

### Compile and run

```bash
gcc -std=c11 -Wall -Wextra -pedantic word_frequency/main.c -o word_frequency
./word_frequency
```

Example:

```text
Enter a sentence: C is fun. I like C because C is powerful.
Enter the word to search for: c
The word "c" occurs 3 time(s).
```

## 2. String Concatenation Without `strcat()`

**Source file:** `string_concatenation/main.c`

- Reads two strings.
- Uses the modular function `concatenate_strings()` to join them.
- Copies characters using loops; it does not call `strcat()`.
- Checks the destination buffer size before copying.

### Compile and run

```bash
gcc -std=c11 -Wall -Wextra -pedantic string_concatenation/main.c -o string_concatenation
./string_concatenation
```

Example:

```text
Enter the first string: Hello
Enter the second string: World
Concatenated string: HelloWorld
```

## Important

Each task has its own `main()` function. Compile the two source files separately. Do not compile both files into one executable, because that causes a multiple-definition-of-`main` linker error.

## Repository structure

```text
c-string-assignment/
├── README.md
├── .gitignore
├── word_frequency/
│   └── main.c
└── string_concatenation/
    └── main.c
```
