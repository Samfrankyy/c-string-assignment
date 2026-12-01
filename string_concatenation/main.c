/*
 * Assignment 2: Concatenate two strings without using strcat().
 * The function checks the destination capacity before copying anything.
 */
#include <stdio.h>
#include <string.h>

/*
 * Append second to first and store the result in destination.
 * Returns 1 on success, or 0 if an argument is invalid or the buffer is small.
 */
int concatenate_strings(char *destination, size_t destination_size,
                        const char *first, const char *second)
{
    size_t first_length;
    size_t second_length;
    size_t i;

    if (destination == NULL || first == NULL || second == NULL ||
        destination_size == 0) {
        return 0;
    }

    first_length = strlen(first);
    second_length = strlen(second);

    /* Ensure there is room for both strings and the final '\0'. */
    if (first_length >= destination_size ||
        second_length >= destination_size - first_length) {
        return 0;
    }

    for (i = 0; i < first_length; ++i) {
        destination[i] = first[i];
    }

    for (i = 0; i < second_length; ++i) {
        destination[first_length + i] = second[i];
    }

    destination[first_length + second_length] = '\0';
    return 1;
}

/* Remove the newline added by fgets, if present. */
static void remove_newline(char *text)
{
    text[strcspn(text, "\n")] = '\0';
}

int main(void)
{
    char first[200];
    char second[200];
    char result[400];

    printf("===== STRING CONCATENATION =====\n");
    printf("Enter the first string: ");
    if (fgets(first, sizeof first, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the first string.\n");
        return 1;
    }
    remove_newline(first);

    printf("Enter the second string: ");
    if (fgets(second, sizeof second, stdin) == NULL) {
        fprintf(stderr, "Error: could not read the second string.\n");
        return 1;
    }
    remove_newline(second);

    if (concatenate_strings(result, sizeof result, first, second)) {
        printf("Concatenated string: %s\n", result);
    } else {
        printf("Error: the strings could not be concatenated.\n");
        return 1;
    }

    return 0;
}
