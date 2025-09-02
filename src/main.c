#include <repl.h>
#include <metaCommands.h>
#include <types.h>
#include "table.h"
#include "statement.h"


int main(void) {
   InputBuffer *input_buffer =  new_input_buffer();
   Table *table = new_table();


   while(1){ 
      Statement statement;
      print_prompt();
      read_input(input_buffer, stdin);
      printf("Input received: %s\n", input_buffer->buffer);
      if(input_buffer->buffer[0] == '.'){
         do_meta_command(input_buffer);
         continue;
      }
      else{
         switch(prepare_statement(input_buffer, &statement)){
            case PREPARE_SUCCESS:
                 execute_statement(&statement, table);

                 break;
            case PREPARE_UNRECOGNIZED_STATEMENT:
                 printf("Unrecognized keyword at start of '%s'.\n", input_buffer->buffer);
                 break;
         }
      }

   }
   return 0;
}