/*
 * Group 7
 * Members:
 * 1. Mikail Adisena - 2606779230
 * 2. Haekal Keiji - 2606778783 
 * 3. Doni Silaban - 2606792724
 * 4. Lyu Haoran - 2606899115 
 * Assignment: PA - Final Project
 * Description: Safe line-based integer input and validation.
 */

#include "juicer.h"

#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int readChoice(const char *prompt, int min, int max)
{
    char line[128];
    char *start;
    char *end;
    long value;
    size_t length;

    printf("%s", prompt);
    fflush(stdout);

    if (fgets(line, sizeof(line), stdin) == NULL) {
        return INPUT_EOF;
    }

    length = strlen(line);
    if (length > 0U && line[length - 1U] != '\n' && !feof(stdin)) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            /* Discard the rest of an overlong input line. */
        }
        printf("Input is too long. Please enter a shorter value.\n");
        return INPUT_INVALID;
    }

    start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }

    if (*start == '\0' || *start == '\n' || *start == '\r') {
        return INPUT_BLANK;
    }

    errno = 0;
    value = strtol(start, &end, 10);

    if (start == end || errno == ERANGE) {
        printf("Invalid input. Please enter a whole number.\n");
        return INPUT_INVALID;
    }

    while (*end != '\0' && isspace((unsigned char)*end)) {
        end++;
    }

    if (*end != '\0') {
        printf("Invalid input. Do not add letters or extra characters.\n");
        return INPUT_INVALID;
    }

    if (value < min || value > max) {
        printf("Choice must be between %d and %d.\n", min, max);
        return INPUT_INVALID;
    }

    return (int)value;
}
