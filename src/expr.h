#pragma once
#include <stdbool.h>
#include <stdlib.h>

//main structure of the program is two linked lists (?) are there more efficient ways to do this? look into
//dynamic arrays. but the stack is a list containing expressions, while the heap is a list containing strings.

enum type {NUMBER, ATOM, STRING, PRIM, CONS, CLOSURE, NIL};

struct expr {
	//always check tag before evaluating expression!
	enum type tag;

	union { 
		double number;
		const char *atom; //pointer to an atom name stored in the atom heap
		const char *string; //pointer to a string
		struct expr (*fprim)(struct expr, struct expr); //pointer to a built in primitive function
		struct expr *cons; //pointer to a (car, cdr) pair. 
		struct expr *closure; //pointer to a closure pair
	} value;
};

//dynamic arr used for stack
typedef struct {
	struct expr *arr;
	int count;
	int capacity;
} stack;

//dynamic arr used for heap
typedef struct {
	char *arr;
	int count;
	int capacity;
} heap;

//return the type tag of given expression
int type(struct expr e);

//return a pointer to the value of the given expression
void *val(struct expr e);

//return true if two expressions point to the same value in memory
bool equ(struct expr a, struct expr b);

//return true if the expression is the empty list. else, return false.
bool not_expr(struct expr e);

//return a new expression when given a tag and a pointer to a value. 
struct expr make_expr(int type, void *p);

//appends an expression to the stack, initializes if there are no elements.
void stack_append(stack *st, struct expr e);

//appends a character to the heap, initializes if there are no elements.
void heap_append(heap *hp, char str);

//when given two values and the current stack pointer, allocate two new cells for car and cdr 
//and return a cons expression that points to cdr.
struct expr cons(struct expr car, struct expr cdr, struct expr *stack_ptr);

//look up string in the atom list. If string is not in atom list, allocate a new
//node for the atom, assign string to the data field of that node, and return an expression
//containing a pointer to the string. If string is in atom list, return a pointer to the string.

//TO IMPLEMENT!!
//struct expr atom(const char *string, struct node *list_start);




