CXX = gcc
INCLUDE = include/
SOURCE = src/*.c
MAIN = shell.c

main:
	$(CXX) $(MAIN) $(SOURCE) -o shell -I $(INCLUDE)

clean:
	rm shell