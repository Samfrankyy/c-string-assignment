/*
 * Assignment 1: Count how many times a word occurs in a sentence.
 * Matching is case-insensitive. Punctuation separates words.
 */
#include <ctype.h>
#include <stdio.h>
#include <string.h>

/* Return non-zero when ch is part of a word. */
static int is_word_character(unsigned char ch)
{
    return isalnum(ch) != 0;
}

/* Compare a sentence word (given by start and length) with target. */
static int word_matches(const char *start, size_t length, const char *target)
{
    size_t i;

    if (strlen(target) != length) {
        return 0;
    }

    for (i = 0; i < length; ++i) {
        unsigned char sentence_char = (unsigned char)start[i];
        unsigned char target_char = (unsigned char)target[i];

        if (tolower(sentence_char) != tolower(target_char)) {
            return 0;
        }
    }

    return 1;
}

/* Count complete-word matches; substrings inside longer words do not count. */
size_t count_word_frequency(const char *sentence, const char *target_word)
{
    size_t count = 0;
    const char *current;

    if (sentence == NULL || target_word == NULL || target_word[0] == '\0') {
        return 0;
    }

    current = sentence;
    while (*current != '\0') {
        const char *word_start;
        size_t word_length;

        while (*current != '\0' && !is_word_character((unsigned char)*current)) {
            ++current;
        }

        word_start = current;
        while (*current != '\0' && is_word_character((unsigned char)*current)) {
            ++current;
        }

        word_length = (size_t)(current - word_start);
        if (word_length > 0 && word_matches(word_start, word_length, target_word)) {
            ++count;
        }
    }

    return count;
}

/* Remove the newline added by fgets, if present. */
static void remove_newline(char *text)
{
    text[strcspn(text, "\n")] = '\0';
}

int main(void)
{
    char sentence[500];
    char target_word[100];

    printf("===== WORD FREQUENCY COUNTER =====\n");
    printf("Enter a sentence: ");
    if (fgets(sentence, sizeof sentence, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the sentence.\n");
        return 1;
    }
    remove_newline(sentence);

    printf("Enter the word to search for: ");
    if (fgets(target_word, sizeof target_word, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the target word.\n");
        return 1;
    }
    remove_newline(target_word);

    if (target_word[0] == '\0') {
        printf("Please enter a non-empty word.\n");
        return 1;
    }

    printf("The word \"%s\" occurs %zu time(s).\n",
           target_word, count_word_frequency(sentence, target_word));

    return 0;
}
