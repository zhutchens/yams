#include <ast.h>
#include <stdio.h>


size_t position;
size_t size;


void advance_position() {
    if (position < size) position++;
}


void free_ast(Node *node) { // recursively free ast 
    if (node == NULL) return;

    free_ast(node -> left);
    free_ast(node -> right);

    free(node);
}


// recursive descent parsing to build tree from bottom up 
Node *parse(Token_Entry *arr, size_t *length) {
    size = *length;
    position = 0;
    return parse_sequence_background(arr);
}


Node *parse_sequence_background(Token_Entry *arr) { // lowest order of precedence, descent starts here 
    Node *left = parse_logical(arr);
    int type;

    while (position < size && (arr[position].type == TOK_SEQUENCE || arr[position].type == TOK_BACKGROUND)) {
        Node *new = malloc(sizeof(Node));

        type = arr[position].type;
        advance_position();

        if (type == TOK_BACKGROUND) new -> type = NODE_BACKGROUND;
        else new -> type = NODE_SEQUENCE;

        new -> left = left;
        new -> right = parse_logical(arr);

        left = new;
    }
    
    return left;
}


Node *parse_logical(Token_Entry *arr) {
    Node *left = parse_pipe(arr);
    int type;

    while (position < size && (arr[position].type == TOK_AND || arr[position].type == TOK_OR)) {
        Node *new = malloc(sizeof(Node));

        type = arr[position].type;
        advance_position();

        if (type == TOK_AND) new -> type = NODE_AND;
        else new -> type = NODE_OR;

        new -> left = left;
        new -> right = parse_pipe(arr);

        left = new;
    }

    return left;
}


Node *parse_pipe(Token_Entry *arr) {
    Node *left = parse_redirection(arr);
    int type;

    while (position < size && arr[position].type == TOK_PIPE) {
        advance_position();
        Node *new = malloc(sizeof(Node));

        new -> type = NODE_PIPE;
        new -> left = left;
        new -> right = parse_redirection(arr);

        left = new;
    }

    return left;
}


Node *parse_redirection(Token_Entry *arr) {
    Node *left = parse_cmd(arr);
    int type;

    while (position < size && (arr[position].type == TOK_REDIR_IN || arr[position].type == TOK_REDIR_OUT || arr[position].type == TOK_APPEND)) {
        Node *new = malloc(sizeof(Node));

        type = arr[position].type;
        advance_position(); 

        if (type == TOK_REDIR_IN) new -> type = NODE_REDIR_IN;
        else if (type == TOK_REDIR_OUT) new -> type = NODE_REDIR_OUT;
        else new -> type = NODE_APPEND;

        new -> filename = arr[position].word; // for redirects, filename should appear after operator. so advance once 
        advance_position(); // now advance again to go to next token

        new -> left = left;
        new -> right = parse_cmd(arr);

        left = new;
    }

    return left;
}


Node *parse_cmd(Token_Entry *arr) { // base case, highest precedence 
    Node *node = malloc(sizeof(Node));
    
    // allocate argv here from *word 
    int i = position;
    int j = 0, k = 0;
    while (i < size && arr[i].type == TOK_WORD) {
        i++;
        j++;
    }

    node -> argv = malloc((j + 1) * sizeof(char*));

    for (k = 0; k < j; k++) 
        if (position < size) 
            node -> argv[k] = arr[position + k].word;
        
    node -> argv[j] = NULL; // null terminate args for execvp

    for (k = 0; k < j; k++) 
        advance_position();

    node -> type = NODE_CMD;
    node -> left = NULL;

    if (position < size && arr[position].type == TOK_WORD) node -> right = parse_cmd(arr);
    else node -> right = NULL;
    
    return node;
}
