OPTIONS = -g -Wall -Wextra -Werror
CC = gcc
OBJ = ./build/main.o ./build/read.o ./build/eval.o ./build/print.o ./build/prim.o ./build/expr.o

lisp : $(OBJ)
	$(CC) $(OPTIONS) -o ./build/lisp $(OBJ)

./build/main.o : ./src/main.c
	$(CC) $(OPTIONS) -c -o ./build/main.o ./src/main.c

./build/read.o : ./src/read.c ./src/read.h
	$(CC) $(OPTIONS) -c -o ./build/read.o ./src/read.c

./build/eval.o : ./src/eval.c ./src/eval.h
	$(CC) $(OPTIONS) -c -o ./build/eval.o ./src/eval.c

./build/print.o : ./src/print.c ./src/print.h
	$(CC) $(OPTIONS) -c -o ./build/print.o ./src/print.c

./build/prim.o : ./src/prim.c ./src/prim.h
	$(CC) $(OPTIONS) -c -o ./build/prim.o ./src/prim.c

./build/expr.o : ./src/expr.c ./src/expr.h
	$(CC) $(OPTIONS) -c -o ./build/expr.o ./src/expr.c 



memcheck :
	valgrind --leak-check=full ./build/lisp

clean : 
	rm $(OBJ) ./build/lisp

.PHONY : memcheck clean
