#include "../include/utils.h"
#include <stdlib.h>
#include <string.h>

char* normalizeInput(const char* input) {
    if (input == NULL) {
        return NULL;
    }

    size_t operatorCount = 0; // '>' and '<' count
    for (size_t i = 0; input[i] != '\0'; i++) {
        if (input[i] == '>' || input[i] == '<') {
            operatorCount++;
            if (input[i+1] == '>') {
                i++; // Skip the next '>' if it's a double '>'
            }
        }
    }

    char* normalizedInput = malloc(strlen(input) + 2 * operatorCount + 1);
    if (normalizedInput == NULL) {
        return NULL;
    }

    size_t i = 0, j = 0;
    while (input[i] != '\0') {
        if (input[i] == '>') {
            if (input[i+1] == '>') {
                normalizedInput[j++] = ' ';
                normalizedInput[j++] = '>';
                normalizedInput[j++] = '>';
                normalizedInput[j++] = ' ';
                i += 2; // Skip the next '>' since it's a double '>'
                continue;
            }
            normalizedInput[j++] = ' ';
            normalizedInput[j++] = '>';
            normalizedInput[j++] = ' ';
            i++;
        } 
        else if (input[i] == '<') {
            normalizedInput[j++] = ' ';
            normalizedInput[j++] = '<';
            normalizedInput[j++] = ' ';
            i++;
        }
        else {
            normalizedInput[j++] = input[i++];
        }
    }
    normalizedInput[j] = '\0';

    return normalizedInput;
}