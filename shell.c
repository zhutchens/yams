#include <stdio.h>
#include <string.h>
#include <lexer.h>
#include <history.h>
#include <ast.h>
#include <exec.h>

int main() {
    char pwd[64];
    char cmd[32];

    char *user = getlogin();
    char *home = getenv("HOME");

    
    char *history_path = malloc(sizeof(char) * 128);
    snprintf(history_path, 128, "%s/.history.txt", home);


    char hostname[16];
    gethostname(hostname, sizeof(hostname));

    Token_Entry *tokens;
    size_t count;

    Node *ast;

    create_history(history_path);

    while (1) {
        getcwd(pwd, sizeof(pwd));
        printf("%s%s%s%s%s%s", user, "@", hostname, ":", pwd, "> ");
        fgets(cmd, sizeof(cmd), stdin);
        cmd[strcspn(cmd, "\n")] = 0;

        write_history(history_path, cmd);
        tokens = lexical_engine(cmd, &count); // split input into tokens
        ast = parse(tokens, &count); // build abstract syntax tree

        exec_ast(ast);
    }

    free_ast(ast);
    free(tokens);
    free(history_path);
}

