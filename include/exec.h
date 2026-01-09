#ifndef _EXECUTE_
#define _EXECUTE_

#include <ast.h>
#include <unistd.h>

int exec_cmd(Node *node);

pid_t fork_util(Node *node, int fd_in, int fd_out, int close_fd, int wait, int *exit_status);

int exec_ast(Node *node);

#endif