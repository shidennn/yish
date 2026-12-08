#include "../include/parser.h"
#include "../include/utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void freeParsedCommand(ParsedCommand* cmd){
    if (cmd == NULL) return;
    for(int i = 0; i < cmd->argc; i++){
        free(cmd->args[i]);
    }
    free(cmd->args);
    cmd->args = NULL;
    cmd->argc = 0;
    free(cmd->outputFile);
    cmd->outputFile = NULL;
    cmd->outputRedirect = 0;
    cmd->outputAppend = 0;
    free(cmd->inputFile);
    cmd->inputFile = NULL;
    cmd->inputRedirect = 0;
}

int parse(char* input, ParsedCommand* cmd){
    if (input == NULL || cmd == NULL){
        printf("Invalid input or command structure\n");
        return -1;
    }
    
    cmd->argc = 0;
    cmd->args = malloc((strlen(input) + 1) * sizeof(char*));
    if (cmd->args == NULL){
        printf("Memory allocation failed\n");
        return -1;
    }
    
    char* normalizedInput = normalizeInput(input);
    if (normalizedInput == NULL){
        printf("Memory allocation failed\n");
        freeParsedCommand(cmd);
        return -1;
    }

    char* token = strtok(normalizedInput, " \t\n");
    while(token != NULL){

        if (strcmp(token, ">") == 0 || strcmp(token, ">>") == 0){
            if (cmd->outputRedirect){
                printf("Multiple output redirections specified\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            if (cmd->argc == 0){
                printf("Output redirection specified but no command provided\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            cmd->outputRedirect = 1;
            cmd->outputAppend = (strcmp(token, ">>") == 0);
            token = strtok(NULL, " \t\n");
            if (token == NULL){
                printf("Output redirection specified but no file provided\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            if (strcmp(token, ">") == 0 || strcmp(token, ">>") == 0 || strcmp(token, "<") == 0){
                printf("invalid output file name\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            cmd->outputFile = malloc(strlen(token) + 1);
            if (cmd->outputFile == NULL){
                printf("Memory allocation failed\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            strcpy(cmd->outputFile, token);

            token = strtok(NULL, " \t\n");
            
            continue;
        }

        if (strcmp(token, "<") == 0){
            if (cmd->inputRedirect){
                printf("Multiple input redirections specified\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            if (cmd->argc == 0){
                printf("Input redirection specified but no command provided\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            cmd->inputRedirect = 1;
            token = strtok(NULL, " \t\n");
            if (token == NULL){
                printf("Input redirection specified but no file provided\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            if (strcmp(token, ">") == 0 || strcmp(token, ">>") == 0 || strcmp(token, "<") == 0){
                printf("invalid input file name\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            cmd->inputFile = malloc(strlen(token) + 1);
            if (cmd->inputFile == NULL){
                printf("Memory allocation failed\n");
                freeParsedCommand(cmd);
                free(normalizedInput);
                return -1;
            }
            strcpy(cmd->inputFile, token);

            token = strtok(NULL, " \t\n");
            
            continue;
        }
        cmd->args[cmd->argc] = malloc(strlen(token) + 1);
        
        if (cmd->args[cmd->argc] == NULL){
            printf("Memory allocation failed\n");
            freeParsedCommand(cmd);
            free(normalizedInput);
            return -1;
        }
        strcpy(cmd->args[cmd->argc], token);
        cmd->argc++;
        token = strtok(NULL, " \t\n");

    }
    free(normalizedInput);
    cmd->args[cmd->argc] = NULL;
    return 0;
}



