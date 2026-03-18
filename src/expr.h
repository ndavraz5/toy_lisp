#pragma once
#include <stdbool.h>
#include <stdlib.h>

//return the value of the given expression.
#define VAL(e) (type(e) == NUMBER? number_val(e) : pointer_val(e))

//return an expression of tag type and value val
#define EXPR(type, val) (type == NUMBER? number_expr(type, val) : pointer_expr(type, val))

enum type {NUMBER, ATOM, STRING, PRIM, CONS, CLOSURE, NIL};

struct expr {
	//always check tag before evaluating expression!
	enum type tag;

	union { 
		double number;
		int pointer;
	} value;
};

//dynamic arr used for stack
typedef struct {
	struct expr *arr;
	int ptr;
	int capacity;
} stack;

//dynamic arr used for heap
typedef struct {
	char *arr;
	int ptr;
	int capacity;
} heap;

//return the type tag of given expression
int type(struct expr e);

//--NEXT TWO FUNCTIONS SHOULD NOT BE USED INDEPENDENTLY-- CALL VAL MACRO AS A WRAPPER
//return a pointer to the value of the given expression
int pointer_val(struct expr e);

//return the number value of the given expression
double number_val(struct expr e);
//----

//return true if two expressions are equivalent (point to the same object in memory, or are the same number)
bool equ(struct expr a, struct expr b);

//return true if the expression is the empty list. else, return false.
bool not_expr(struct expr e);

//FOR NEXT TWO EXPRESSIONS -- CALL EXPR MACRO AS A WRAPPER
//return a new expression when given a tag and a pointer or number
struct expr number_expr(int type, double num);
struct expr pointer_expr(int type, int ptr);
//--

//appends an expression to the stack, initializes if there are no elements.
void stack_append(stack *st, struct expr e);

//appends a character to the heap, initializes if there are no elements.
void heap_append(heap *hp, char str);

struct expr atom(const char *str, heap *hp);

//when given two values and the current stack pointer, allocate two new cells for car and cdr 
//and return a cons expression that points to cdr.
struct expr cons(struct expr car, struct expr cdr, struct expr *stack_ptr);

//look up string in the atom list. If string is not in atom list, allocate a new
//node for the atom, assign string to the data field of that node, and return an expression
//containing a pointer to the string. If string is in atom list, return a pointer to the string.

//TO IMPLEMENT!!
//struct expr atom(const char *string, struct node *list_start);




