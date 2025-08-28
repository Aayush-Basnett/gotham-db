#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "repl.h"
#include <assert.h>
#include "fileio.h"

/*
typedef struct{
    char* buffer; //heap pointer holding typed line
    size_t buffer_length; //allocated size, data type size_t is simply unsigned int with greater capacity
    ssize_t input_length; //actual length used, data type is a normal int(signed and unsigned -1 for error) with greater capacity
} InputBuffer;

*/

InputBuffer* new_input_buffer(void){
    /*
    Empty Container to safely hold user input lines
    Param: none
    Return: pointer to input buffer
    */
    InputBuffer* ib = malloc(sizeof(InputBuffer));
    ib->buffer = NULL;
    ib->buffer_length = 0;
    ib->input_length = 0;
    return ib;
}

void print_prompt(){
    /*
    prints a prompt to the user. We do this before reading each line of input.
    */
    printf("GothamDb > ");
}

void read_input(InputBuffer* input_buffer, FILE *stream){
    /*
    Reads the number of bytes read from stdin and a input file
    */
    ssize_t bytes_read = getline(&(input_buffer->buffer), &(input_buffer->buffer_length), stream);
    //buffer is simply a temp storage box in memory
    //in getline(char **lineptr, size_t *n, FILE *stream); 
    // **lineptr this is the address where we wanna store the line we just read
    // *n is the pointer to the number that tells us how much space current buffer has, if box/buffer isn't big enough then it'll grow automatically
    //stream : the input stream to read from. We’ll be reading from standard input.
    //return value : the number of bytes read, which may be less than the size of the buffer.

    if (bytes_read<=0){
        printf("Error reading the input\n");
        exit(EXIT_FAILURE);
    }
    input_buffer->input_length = bytes_read - 1; //to remove new line
    input_buffer->buffer[bytes_read - 1] = 0; //replace new line with a string marker '\0'
}

void free_input_buffer(InputBuffer* input_buffer){
    /*
    frees the memory allocated for our inputBuffer
    */
    free(input_buffer->buffer);
    free(input_buffer);
}


static void run_tests(void){
    //Test cases

    //test1: testing new_input_buffer, empty
    InputBuffer *test_buff1 = new_input_buffer();
    assert(test_buff1 != NULL);              // fails if malloc broke
    assert(test_buff1->buffer == NULL);      // we expect NULL
    assert(test_buff1->buffer_length == 0);  // we expect 0
    assert(test_buff1->input_length == 0);   // we expect 0
    free_input_buffer(test_buff1);
    

    
    //testing read input

    //test 1
    InputBuffer *test_inp1 = new_input_buffer();
    // printf("Reading input file: \n");
    //Writing predictable input to file 
    char fileName[] = "gotham.txt";
    write_to_file(fileName, "Some random text for test\n");

    FILE *f = fopen(fileName, "r");
    assert(f != NULL);


    read_input(test_inp1, f);
    fclose(f);


    assert(strcmp(test_inp1->buffer, "Some random text for test") == 0);
    assert(test_inp1->buffer != NULL);          // buffer must exist now
    assert(test_inp1->input_length == strlen("Some random text for test"));


    free_input_buffer(test_inp1);
    remove_file(fileName);

    // test 2: empty file (should read nothing but stay valid)
    InputBuffer *test_inp2 = new_input_buffer();
    write_to_file(fileName, "\n");  // just a newline
    FILE *f2 = fopen(fileName, "r");
    assert(f2 != NULL);

    read_input(test_inp2, f2);
    fclose(f2);

    assert(strcmp(test_inp2->buffer, "") == 0);   // buffer should be empty string
    assert(test_inp2->input_length == 0);         // length should be 0
    free_input_buffer(test_inp2);
    remove_file(fileName);


    // test 3: very short input
    InputBuffer *test_inp3 = new_input_buffer();
    write_to_file(fileName, "A\n");  // single char
    FILE *f3 = fopen(fileName, "r");
    assert(f3 != NULL);

    read_input(test_inp3, f3);
    fclose(f3);

    assert(strcmp(test_inp3->buffer, "A") == 0);
    assert(test_inp3->input_length == 1);
    free_input_buffer(test_inp3);
    remove_file(fileName);


    // test 4: long input (stress memory growth)
    InputBuffer *test_inp4 = new_input_buffer();
    write_to_file(fileName,
        "This is a deliberately very long line to test whether getline grows "
        "the buffer correctly and stores all characters without truncation\n");

    FILE *f4 = fopen(fileName, "r");
    assert(f4 != NULL);

    read_input(test_inp4, f4);
    fclose(f4);

    assert(strstr(test_inp4->buffer, "deliberately very long line") != NULL); // substring check
    assert(test_inp4->input_length > 50);  // should definitely be long
    free_input_buffer(test_inp4);
    remove_file(fileName);


}
void repl(void){

    run_tests();
    printf("Testing Done lil bro \n");



    
    

}
