#include <exec.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <history.h>


int exec_cmd(Node *node) {    
    if (strcmp(node -> argv[0], "history") == 0) {
        char *home = getenv("HOME");
        char *history_path = malloc(sizeof(char) * 128);

        snprintf(history_path, 128, "%s/.history.txt", home);

        display_history(history_path);
        free(history_path);
        return 0;
    }

    if (execvp(node -> argv[0], node -> argv) == -1) {
        perror(node -> argv[0]);
        return 1;
    }

    return 0;
}


pid_t fork_util(Node *node, int fd_in, int fd_out, int close_fd, int wait, int *exit_status) {
    pid_t id = fork();
    int status;

    if (id == 0) {

        if (close_fd != -1) 
            close(close_fd);

        if (fd_in != STDIN_FILENO) {
            dup2(fd_in, STDIN_FILENO);
            close(fd_in);
        }

        if (fd_out != STDOUT_FILENO) {
            dup2(fd_out, STDOUT_FILENO);
            close(fd_out);
        }

        _exit(exec_cmd(node));
    } else if (id == -1) {
        perror("fork");
        return -1;
    }

    if (wait) {
        waitpid(id, &status, 0);
        if (exit_status != NULL) {
            if (WIFEXITED(status)) 
                status = WEXITSTATUS(status);
            else
                *exit_status = 1;
        }
    }
        
    return id;
}


int exec_ast(Node *node) {
    if (node == NULL) return 0; // base case 

    int fd[2];
    pid_t id, id2;

    int redir_fd, exec_status, exit_status, saved, status;

    switch (node -> type) {
        case NODE_CMD:
            if (strcmp(node -> argv[0], "quit") == 0 || strcmp(node -> argv[0], "exit") == 0) exit(0);

            if (strcmp(node -> argv[0], "cd") == 0) {
                status = chdir(node -> argv[1]);
                if (status == -1) {
                    perror(node -> argv[1]);
                    return 1;
                }
                return 0;
            }

            fork_util(node, STDIN_FILENO, STDOUT_FILENO, -1, 1, &exit_status);
            return exit_status;

        case NODE_PIPE:
            id = pipe(fd);
            if (id == -1) {
                perror("pipe");
                return 1;
            }
            
            id = fork_util(node -> left, STDIN_FILENO, fd[1], fd[0], 0, NULL);
            id2 = fork_util(node -> right, fd[0], STDOUT_FILENO, fd[1], 0, NULL);

            close(fd[0]);
            close(fd[1]);

            waitpid(id, NULL, 0);
            waitpid(id2, &exec_status, 0);

            if (WIFEXITED(exec_status)) return WEXITSTATUS(exec_status);
            return exec_status;

        case NODE_AND:
            exec_status = exec_ast(node -> left);
            if (exec_status == 0) // only run right if left succeeded
                return exec_ast(node -> right);    
            
            return exec_status;

        case NODE_OR:
            exec_status = exec_ast(node -> left);
            if (exec_status != 0) // only run right if left failed 
                return exec_ast(node -> right);

            return exec_status;

        case NODE_SEQUENCE:
            exec_ast(node -> left);
            return exec_ast(node -> right);

        case NODE_BACKGROUND:
            fork_util(node -> left, STDIN_FILENO, STDOUT_FILENO, -1, 0, NULL); // run in background. do not wait
            exec_ast(node -> right);
            break;

        case NODE_APPEND:
            redir_fd = open(node -> filename, O_APPEND | O_CREAT | O_WRONLY, 0644);
            if (redir_fd < 0) {
                perror(node -> filename);
                return 1;
            }

            saved = dup(STDOUT_FILENO);
            dup2(redir_fd, STDOUT_FILENO);
            close(redir_fd);

            exec_status = exec_ast(node -> left);

            dup2(saved, STDOUT_FILENO);
            close(saved);

            return exec_status;

        case NODE_REDIR_IN:
            redir_fd = open(node -> filename, O_RDONLY);
            if (redir_fd < 0) {
                perror(node -> filename);
                return 1;
            }

            saved = dup(STDIN_FILENO);
            dup2(redir_fd, STDIN_FILENO);
            close(redir_fd);

            exec_status = exec_ast(node -> left);

            dup2(saved, STDIN_FILENO);
            close(saved);

            return exec_status;

        case NODE_REDIR_OUT:
            redir_fd = open(node -> filename, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            if (redir_fd < 0) {
                perror(node -> filename);
                return 1;
            }

            saved = dup(STDOUT_FILENO);
            dup2(redir_fd, STDOUT_FILENO);
            close(redir_fd);

            exec_status = exec_ast(node -> left);

            dup2(saved, STDOUT_FILENO);
            close(saved);

            return exec_status;
    }
}

