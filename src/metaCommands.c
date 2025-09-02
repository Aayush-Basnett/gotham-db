#include "types.h"
#include "repl.h"
#include <stdlib.h>
#include <strings.h>
#include <stdio.h>
#include <fileio.h>

MetaCommandResult do_meta_command(InputBuffer* input_buffer){
    /*
    Executes the meta command
    Under development so can only exit
    Param: input_buffer
    */
    
    if(strcasecmp(input_buffer->buffer, ".exit") == 0) {
        free_input_buffer(input_buffer);
        exit(EXIT_SUCCESS); //same as exit(0) which just means program ended successfully
    }
    else if(strcasecmp(input_buffer->buffer, ".help") == 0) {
        printf("Help documentation is thrown here.\n");
        return META_COMMAND_SUCCESS;
    }
    else{
        return META_COMMAND_UNRECOGNIZED_COMMAND;
    }
    

}

// static void run_tests(void){
//     /*
//     Runs a series of tests to ensure our input reading and buffer management works correctly.
//     */
//     // const char *fileName = "test_input.txt";

//     // // test 1: exit input
//     // InputBuffer *test_inp1 = new_input_buffer();
//     // write_to_file(fileName, ".exit\n");  // write a line to the file
//     // FILE *f1 = fopen(fileName, "r");
//     // assert(f1 != NULL);

//     // read_input(test_inp1, f1);
//     // fclose(f1);




//     // assert();
//     // free_input_buffer(test_inp1);
//     // remove_file(fileName); //clean up the test file after use

    
// }


