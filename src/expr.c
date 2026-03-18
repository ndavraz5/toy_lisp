#include "expr.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>
#include <assert.h>

//return the type tag of given expression
int type(struct expr e) {
	return e.tag; 
}



//return true if expression is the empty list. else, return false.
bool not_expr(struct expr e) {
	return e.tag == NIL;
}

//appends expression e to the end of stack st. allocates more memory if stack is full.
//NOTE: always pass by reference to have side effects on program stack!
void stack_append(stack *st, struct expr e) {
	if (st->count >= st->capacity) {
		if (st->capacity == 0) {
			st->capacity = 5;
		} else {
			st->capacity *= 2;
		}
		st->arr = realloc(st->arr, st->capacity*sizeof(struct expr));
	}
	st->arr[st->count] = e;
	st->count++;
}

//IMPORTANT: you will need to incorporate this into atom();
void heap_append(heap *hp, char ch) {
	if (hp->count >= hp->capacity) {
		if (hp->capacity == 0) {
			hp->capacity = 5;
		} else {
			hp->capacity *= 2;
		}
		hp->arr = realloc(hp->arr, hp->capacity*sizeof(char));
	}
	hp->arr[hp->count] = ch;
	hp->count++;
}


int main(void) {
	stack call_stack = {0};
	
	for (double i = 0; i < 20; i++) {
		struct expr a = {.tag=NUMBER, .value.number=i};
		stack_append(&call_stack, a);
	}
	
	for (int i = 0; i < 20; i++) {
		printf("%f\n", call_stack.arr[i].value.number);
	}
	free(call_stack.arr);
}
