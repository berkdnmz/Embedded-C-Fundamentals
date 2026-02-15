#ifndef INC_MY_STRING_H_
#define INC_MY_STRING_H_

#include <stdint.h> // For fixed-width integer types such as uint32_t
#include <stddef.h> // For size_t type

uint32_t my_strlen(const char *str); // Returns the length of a null-terminated string

void my_strcpy(char *dest, const char *src); // String copy function

int my_strcmp(const char *s1, const char *s2); // Compares two null-terminated strings

void *my_memset(void *ptr, int value, size_t num); // Sets num bytes of memory starting at ptr to value

void *my_memcpy(void *dest, const void *src, size_t num); // Copies a block of memory from src to dest

void *my_memmove(void *dest, const void *src, size_t num);	// Copies num bytes from src to dest, safely handling overlapping memory regions

#endif /* INC_MY_STRING_H_ */
