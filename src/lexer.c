#include <lexer.h>
#include <string.h>
#include <history.h>


int is_operator(char *c) {
    return *c == '|' || *c == '>' || *c == '<' || *c == ';' || *c == '&';
}


void add_token(Token_Entry arr[], char* in, Token token, size_t *count) {
    arr[*count].type = token;
    arr[*count].word = strdup(in);
    (*count)++;
}


Token_Entry *lexical_engine(char *input, size_t *count) {
    char *c = input;
    *count = 0;
    Token_Entry *tokens = malloc(sizeof(Token_Entry) * 64);

    while (*c != '\0') {
        if (*c == ' ' || *c == '\t' || *c == '\n') { // skip noninformative characters
            c++;
            continue;
        }

        if (*c == '\0') break;

        if (is_operator(c)) { // found operator
            if (*c == '|' && *(c + 1) == '|') { // OR
                add_token(tokens, "||", TOK_OR, count);
                c += 2;
            } else if (*c == '&' && *(c + 1) == '&') { // AND
                add_token(tokens, "&&", TOK_AND, count);
                c += 2;
            } else if (*c == '>' && *(c + 1) == '>') { // APPEND
                add_token(tokens, ">>", TOK_APPEND, count);
                c += 2;
            } else if (*c == '|') {
                add_token(tokens, "|", TOK_PIPE, count);
                c += 1;
            } else if (*c == '&') {
                add_token(tokens, "&", TOK_BACKGROUND, count);
                c += 1;
            } else if (*c == '>') {
                add_token(tokens, ">", TOK_REDIR_OUT, count);
                c += 1;
            } else if (*c == '<') {
                add_token(tokens, "<", TOK_REDIR_IN, count);
                c += 1;
            } else if (*c == ';') {
                add_token(tokens, ";", TOK_SEQUENCE, count);
                c += 1;
            }
        } else { // found argument
            char* start = c;
            while (*c != '\0' && !is_operator(c) && *c != ' ' && *c != '\t' && *c != '\n') 
                c++;

            char *word = strndup(start, c - start); // duplicate from starting to ending for entire arg
            add_token(tokens, word, TOK_WORD, count);
        }
    }
    return tokens;
}