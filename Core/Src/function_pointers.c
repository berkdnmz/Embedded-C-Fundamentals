#include "function_pointers.h"


int execute_operation(int a, int b, int (*operation_function)(int, int)){
	int result = operation_function(a, b); // Execute operation using function pointer.
	return result;
}


int add(int a, int b){
	return a + b;
}


int subtract(int a, int b){
	return a - b;
}



int multiply(int a, int b){
	return a * b;
}
