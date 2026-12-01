#include "../include/utils.h"
#include <stdlib.h>
#include <string.h>

char* normalizeInput(const char* input) {
    if (input == NULL) {
        return NULL;
    }

    size_t gCount = 0; // '>' count
    for (size_t i = 0; input[i] != '\0'; i++) {
        if (input[i] == '>') {
            gCount++;
        }
    }

    char* normalizedInput = malloc(strlen(input) + 2 * gCount + 1);
    if (normalizedInput == NULL) {
        return NULL;
    }

    size_t i = 0, j = 0;
    while (input[i] != '\0') {
        if (input[i] == '>') {
            normalizedInput[j++] = ' ';
            normalizedInput[j++] = '>';
            normalizedInput[j++] = ' ';
            i++;
        } else {
            normalizedInput[j++] = input[i++];
        }
    }
    normalizedInput[j] = '\0';

    return normalizedInput;
}