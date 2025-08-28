#ifndef REPL_H
#define REPL_H
#include <stddef.h>   
#include <sys/types.h> 
#include <stdio.h>

typedef struct {
    char* buffer;          // pointer to typed line
    size_t buffer_length;  // allocated size
    ssize_t input_length;  // actual used length
} InputBuffer;

// Public functions
InputBuffer* new_input_buffer(void);
void read_input(InputBuffer* input_buffer, FILE* stream);
void free_input_buffer(InputBuffer* input_buffer);
void print_prompt(void);
void repl(void);

#endif
