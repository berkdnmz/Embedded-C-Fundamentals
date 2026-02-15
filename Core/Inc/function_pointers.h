#ifndef FUNCTION_POINTERS_H
#define FUNCTION_POINTERS_H

/**
 * @brief Executes a mathematical operation on two integers using a callback function.
 * @param a The first operand.
 * @param b The second operand.
 * @param operation_function A pointer to the function that will be executed.
 * @return The result of the operation
*/
int execute_operation(int a, int b, int (*operation_function)(int, int));


/**
 * @brief Adds two integer.
 * @param a The first integer.
 * @param b The second integer.
 * @return The addition result.
 */
int add(int a, int b);


/**
 * @brief Subtracts two integers.
 * @param a The first integer.
 * @param b The second integer.
 * @return The difference of the two integers.
 */
int subtract(int a, int b);


/**
 * @brief Multiplies two integers.
 * @param a The first integer.
 * @param b The second integer.
 * @return The multiplication result.
 */
int multiply(int a, int b);

#endif
