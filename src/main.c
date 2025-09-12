#include <repl.h>
#include <metaCommands.h>
#include <types.h>
#include "table.h"
#include "statement.h"
#include <stdbool.h>
#include <unistd.h> 
#include <stdlib.h>

int main(int argc, char* argv[]){ 
   if(argc < 2){
      printf("Must supply a database filename.\n");
      exit(EXIT_FAILURE);
   }
   char* filename = argv[1];
   Table* table = db_open(filename); //new table

   InputBuffer *input_buffer =  new_input_buffer();

   bool interactive = isatty(fileno(stdin));  // true if running in a tty (user in keyboard), false if piping a file through files

   if(interactive) print_prompt();
   while(1){ 
      read_input(input_buffer, stdin);
      if(input_buffer->buffer[0] == '\0'){
         if(interactive) print_prompt();
         continue; //ignore empty input
      }
      else if(input_buffer->buffer[0] == '#'){
         if(interactive) print_prompt();
         continue; //ignore file comments
      }    
      else{
         printf("Input received: %s\n", input_buffer->buffer);
         if(input_buffer->buffer[0] == '.'){
            bool isvalid = (do_meta_command(input_buffer, table)==META_COMMAND_SUCCESS);
            if(interactive) print_prompt();
            if(!isvalid) printf("Unrecognized command '%s'\n", input_buffer->buffer);
         continue;
         }
         Statement statement;
         switch(prepare_statement(input_buffer, &statement)){

            case PREPARE_SUCCESS:
                  execute_statement(&statement, table);
                  break;
            case PREPARE_UNRECOGNIZED_STATEMENT:
                  printf("Unrecognized keyword at start of '%s'.\n", input_buffer->buffer);
                  break;
            case PREPARE_STRING_TOO_LONG:
                  printf("String is too long in '%s'.\n", input_buffer->buffer);
                  break;
            case PREPARE_NEGATIVE_ID:
                  printf("ID must be a positive integer in '%s'.\n", input_buffer->buffer);
                  break;
         }
         if(interactive) print_prompt();

      }

   }
   return 0;
}