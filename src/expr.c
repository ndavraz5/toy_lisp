#include "expr.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>


//return the type tag of given expression
int type(struct expr e) {
	return e.tag; 
}

//return the value of the expression's pointer field -- use by calling VAL
int pointer_val(struct expr e) {
	return e.value.pointer;
}

//return the value of the expression's number field
double number_val(struct expr e) {
	return e.value.number;
}

bool equ(struct expr a, struct expr b) {
	if (type(a) != type(b)) {
		return false;
	} else if (VAL(a) != VAL(b)) {
		return false;
	} else {
		return true;
	}
}

//return true if expression is the empty list. else, return false.
bool not_expr(struct expr e) {
	return e.tag == NIL;
}

struct expr number_expr(int type, double num) {
	struct expr e = {.tag=type, .value.number=num};
	return e;
}

struct expr pointer_expr(int type, int ptr) {
	struct expr e = {.tag=type, .value.pointer=ptr};
	return e;
}

//remember -- you renamed hp to hp_ptr and hp is 'heap'
struct expr atom(const char *str, heap *hp) {
	//UNFINISHED
}

//appends expression e to the end of stack st. allocates more memory if stack is full.
//aborts if realloc fails to reallocate memory (i.e. returns a NULL pointer).
//NOTE: always pass by reference to have side effects on program stack!
void stack_append(stack *st, struct expr e) {
	if (st->ptr >= st->capacity) {
		if (st->capacity == 0) {
			st->capacity = 5;
		} else {
			st->capacity *= 2;
		}
		st->arr = realloc(st->arr, st->capacity*sizeof(struct expr));
		if (st->arr == NULL) {
			abort();
		}	
	}
	st->arr[st->ptr] = e;
	st->ptr++;
}

//appends char ch to the end of heap hp. allocates more memory if heap is full. 
//aborts if realloc fails.
void heap_append(heap *hp, char ch) {
	if (hp->ptr >= hp->capacity) {
		if (hp->capacity == 0) {
			hp->capacity = 5;
		} else {
			hp->capacity *= 2;
		}
		hp->arr = realloc(hp->arr, hp->capacity*sizeof(char));
		if (hp->arr == NULL) {
			abort();
		}
	}
	hp->arr[hp->ptr] = ch;
	hp->ptr++;
}


