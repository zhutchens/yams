#ifndef _LEXER_
#define _LEXER_

#include <stdlib.h>

typedef enum {
    TOK_WORD,
    TOK_BACKGROUND,
    TOK_SEQUENCE,
    TOK_PIPE,
    TOK_REDIR_IN,
    TOK_REDIR_OUT,
    TOK_APPEND,
    TOK_AND,
    TOK_OR,
} Token;

typedef struct Token_Entry {
    char *word;
    Token type;
} Token_Entry;

int is_operator(char *c);
void add_token(Token_Entry arr[], char* in, Token token, size_t *count);
Token_Entry *lexical_engine(char *cmd, size_t *count);

#endif
