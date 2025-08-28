#include <types.h>
#include <strings.h>
#include "repl.h"

PrepareResult prepare_statement(InputBuffer *input_buffer, Statement *statement){
    /*
    The SQL compiler
    */
   if(strncasecmp(input_buffer->buffer, "insert", 6) == 0 ){
        statement->type = STATEMENT_INSERT;
        return PREPARE_SUCCESS;
   }
   if(strncasecmp(input_buffer->buffer, "select", 6) == 0 ){
        statement->type = STATEMENT_SELECT;
        return PREPARE_SUCCESS;
   }
   return PREPARE_UNRECOGNIZED_STATEMENT;

}

void execute_statement(Statement *statement){
     switch(statement->type){
          case(STATEMENT_INSERT):
               printf("pseudo insertion done\n");\
               break;
          case(STATEMENT_SELECT):
               printf("pseudo selection done\n");     
               break;
     }


}
