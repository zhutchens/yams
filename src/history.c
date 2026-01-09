#include <history.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>

void create_history(char *filename) {
    open(filename, O_CREAT, 0644);
}

void write_history(char *filename, char *cmd) {
    FILE *f = fopen(filename, "a");
    if (f == NULL) {
        perror(filename);
        return;
    }
    fputs(cmd, f);
    fputs("\n", f);
    fclose(f);
}


void display_history(char *filename) {
    FILE *f = fopen(filename, "r");
    char content[64];

    while(fgets(content, sizeof(content), f)) 
        printf("%s", content);

    fclose(f);
}

