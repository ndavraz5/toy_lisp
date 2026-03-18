#include <stdio.h>
#include <stdlib.h>
#include "expr.h"

struct expr nil, tru, err;

int main(void) {
	stack call_stack = {0};
	heap str_heap = {0};

	nil = EXPR(NIL, 0);
	err = atom("ERR");
	tru = atom("#t");
	
	for (double i = 0; i < 20; i++) {
		struct expr a = {.tag=NUMBER, .value.number=i};
		stack_append(&call_stack, a);
	}
	
	for (int i = 0; i < 20; i++) {
		printf("%f\n", call_stack.arr[i].value.number);
	}

	for (char c = 65; c < 91; c++) {
		heap_append(&str_heap, c);
	}

	for (int i = 0; i < 26; i++) {
		printf("%c\n", str_heap.arr[i]);
	}

	free(call_stack.arr);
	free(str_heap.arr);
}
