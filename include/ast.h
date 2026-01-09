#ifndef _AST_
#define _AST_

#include <lexer.h>
#include <stdlib.h>

typedef enum {
    NODE_CMD, // commands/words
    NODE_AND, // &&
    NODE_OR, // ||
    NODE_BACKGROUND, // &
    NODE_PIPE, // |
    NODE_SEQUENCE, // ;
    NODE_REDIR_IN, // <
    NODE_REDIR_OUT, // >
    NODE_APPEND, // >>
} Node_Type;


typedef struct Node { // tree structure for AST 
    struct Node *left;
    struct Node *right;
    Node_Type type;
    char *filename;
    char **argv;
} Node;


void advance_position();
void free_ast(Node *node);


Node *parse(Token_Entry *arr, size_t *length);
Node *parse_logical(Token_Entry *arr);
Node *parse_sequence_background(Token_Entry *arr);
Node *parse_redirection(Token_Entry *arr);
Node *parse_pipe(Token_Entry *arr);
Node *parse_cmd(Token_Entry *arr);


#endif