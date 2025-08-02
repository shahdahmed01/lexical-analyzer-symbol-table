#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <stdlib.h>

#define MAX_IDENTIFIERS 100

char *keywords[] = {"int", "float", "char", "if", "else", "while", "return", "for", "void"};
int keywordCount = 9;

char *symbolTable[MAX_IDENTIFIERS];
int identifierCount = 0;

int totalKeywords = 0;
int totalIdentifiers = 0;
int totalNumbers = 0;
int totalSymbols = 0;

int isKeyword(char *word) {
    for (int i = 0; i < keywordCount; i++) {
        if (strcmp(word, keywords[i]) == 0)
            return 1;
    }
    return 0;
}

int isIdentifierNew(char *id) {
    for (int i = 0; i < identifierCount; i++) {
        if (strcmp(symbolTable[i], id) == 0)
            return 0;
    }
    return 1;
}

void addToSymbolTable(char *id) {
    if (identifierCount < MAX_IDENTIFIERS && isIdentifierNew(id)) {
        symbolTable[identifierCount] = strdup(id);
        identifierCount++;
    }
}

void printToken(char *token, int lineNumber) {
    if (isKeyword(token)) {
        printf("[Line %d] Keyword: %s\n", lineNumber, token);
        totalKeywords++;
    } else if (isdigit(token[0])) {
        printf("[Line %d] Number: %s\n", lineNumber, token);
        totalNumbers++;
    } else {
        printf("[Line %d] Identifier: %s\n", lineNumber, token);
        totalIdentifiers++;
        addToSymbolTable(token);
    }
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <source file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Error opening file\n");
        return 1;
    }

    char ch;
    char token[100];
    int i = 0, lineNumber = 1;

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            lineNumber++;
        }

        if (isalnum(ch) || ch == '_') {
            token[i++] = ch;
        } else {
            if (i > 0) {
                token[i] = '\0';
                printToken(token, lineNumber);
                i = 0;
            }
            if (!isspace(ch)) {
                printf("[Line %d] Symbol: %c\n", lineNumber, ch);
                totalSymbols++;
            }
        }
    }

    if (i > 0) {
        token[i] = '\0';
        printToken(token, lineNumber);
    }

    fclose(fp);

    printf("\n--- Summary ---\n");
    printf("Keywords: %d\n", totalKeywords);
    printf("Identifiers: %d\n", totalIdentifiers);
    printf("Numbers: %d\n", totalNumbers);
    printf("Symbols: %d\n", totalSymbols);

    FILE *symOut = fopen("output/symbol_table.txt", "w");
    if (symOut) {
        fprintf(symOut, "--- Symbol Table ---\n");
        for (int j = 0; j < identifierCount; j++) {
            fprintf(symOut, "%s\n", symbolTable[j]);
        }
        fclose(symOut);
        printf("\nSymbol table saved to output/symbol_table.txt\n");
    } else {
        printf("\nFailed to save symbol table.\n");
    }

    return 0;
}
