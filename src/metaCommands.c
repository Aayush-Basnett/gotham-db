#include "types.h"
#include "repl.h"
#include <stdlib.h>
#include <strings.h>
#include <stdio.h>
#include <fileio.h>
#include "table.h"

MetaCommandResult do_meta_command(InputBuffer* input_buffer, Table* table){
    /*
    Executes the meta command
    Under development so can only exit
    Param: input_buffer
    */
    
    if(strcasecmp(input_buffer->buffer, ".exit") == 0) {
        db_close(table); //close the database and flush all pages to disk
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




