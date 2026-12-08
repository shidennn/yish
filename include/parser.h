#ifndef PARSER_H
#define PARSER_H

typedef struct{
	char** args;
	int argc;

	int outputRedirect;
	int outputAppend;
	char* outputFile;

	int inputRedirect;
	char* inputFile;
}ParsedCommand;

void freeParsedCommand(ParsedCommand* cmd);
int parse(char* input, ParsedCommand* cmd);

#endif
