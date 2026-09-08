/*
 * utils.c
 *
 *  Created on: Aug 21, 2026
 *      Author: andre
 */

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "headers/utils.h"

#define EXIT_MEMORY_ALLOCATION_FAILURE 21

void* ugh_malloc(const size_t size) {
	assert(size > 0);
    void* ptr = malloc(size);
    if(
    	#ifdef __GNUC__
    		__builtin_expect(ptr == NULL, 0)
		#else
			ptr == NULL
		#endif
	) {
        fprintf(stderr, "FATAL: MEMALLOC: Failed to malloc %zu bytes.\n", size);
        exit(EXIT_MEMORY_ALLOCATION_FAILURE);
    }
    return ptr;
}

void* ugh_calloc(const size_t num, const size_t size) {
	assert(num > 0);
	assert(size > 0);
    void* ptr = calloc(num, size);
    if(
    	#ifdef __GNUC__
    		__builtin_expect(ptr == NULL, 0)
		#else
			ptr == NULL
		#endif
	) {
        fprintf(stderr, "FATAL: MEMALLOC: failed to calloc %zu bytes.\n", (size*num));
        exit(EXIT_MEMORY_ALLOCATION_FAILURE);
    }
    return ptr;
}

void* ugh_realloc(void* oldPtr, const size_t size) {
	assert(oldPtr != NULL);
	assert(size > 0);
    void* ptr = realloc(oldPtr, size);
    if(
    	#ifdef __GNUC__
    		__builtin_expect(ptr == NULL, 0)
		#else
			ptr == NULL
		#endif
	) {
        fprintf(stderr, "FATAL: MEMALLOC: failed to realloc %zu bytes.\n", size);
        exit(EXIT_MEMORY_ALLOCATION_FAILURE);
    }
    return ptr;
}
