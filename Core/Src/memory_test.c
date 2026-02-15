#include "memory_test.h"
#include <stdlib.h>
#include <stdint.h>

void test_heap_allocation(void){

	// 1. STACK VARIABLE
	// Created automatically in Stack memory.
	// It is destroyed when the function exits.
	int stack_variable = 10;

	// 2. HEAP VARIABLE
	// Allocated manually using malloc() from heap memory.
	// It stays is memory until we call free()
	int *heap_pointer = (int*)malloc(sizeof(int));

	// Check if memory was allocated successfully
	if (heap_pointer != NULL){
		*heap_pointer = stack_variable + 10;
	}

	// SET BREAKPOINT HERE
	// Check the addresses of stack_variable and heap_pointer

	free(heap_pointer);

}

void sabotage_heap(void){
	int counter = 0;

	while(1){
		// 1. ALLOCATE: Ask for 100 Bytes from heap
		// We cast to (char*) because char is 1 byte suitable for raw memory
		char *ptr = (char*)malloc(100);

		// 2. CHECK: Did we get the memory?
		if (ptr == NULL){
			// ALLOCATION FAILED! RAM is completely full.
			// The heap collided with the stack or hit the limit

			// --> PLACE BREAKPOINT HERE <--
			// Inspect 'counter' variable to see how many blocks we got.
			break;
		}

		// 3. THE LEAK: We intentionally DO NOT call free(ptr).
		// We also mark the memory to prove we own it.
		*ptr = 0xAA;

		// Increment the thief counter
		counter++;
	}

}


volatile int survivor_depth = 0;
// WARNING: This causes a STACK OVERFLOW crash!
void stack_overflow_test(int depth){
	survivor_depth = depth;

	// 1. Variable to occupy Stack space (Payload)
	// We allocate 1 KB (250 * 4 bytes) per call to fill the stack quickly
	// Marked as 'volatile' to prevent the compiler from optimizing it away.
	volatile int dummy_array[250];

	// Fill the array (to ensure the compiler doesn't discard it)
	dummy_array[0] = depth;

	// 2. Control for Breakpoint (Optional)
	// Use this to monitor the memory address.
	// Track the address of '&depth' to observe the Stak growing downards.

	// 3. RECURSION: Call itself again (Infinite Loop)
	stack_overflow_test(depth + 1);
}
