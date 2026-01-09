# yams
## Description
Toy shell implementation with various features including
- Built in features such as cd and history
- Lexical engine to split input command into tokens
- Recursive descent parsing to construct an abstract syntax tree
- AST Execution using fork(), execvp(), dup(), pipe(), and more
- Basic operator support, including:
    - pipe |
    - and &&
    - background &
    - sequence ;
    - or ||
    - append >>
    - redirection (<, >)

## Running the shell
- Clone
```
git clone https://github.com/zhutchens/yams.git
```
- Make
```
make
```
- Run
```
./shell
```
