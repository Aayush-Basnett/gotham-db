#include <types.h>
#include <strings.h>
#include "repl.h"
#include "table.h"
#include "statement.h"
#include "rows.h"

PrepareResult prepare_statement(InputBuffer *input_buffer, Statement *statement){
    /*
    The SQL compiler
    */
   if(strncasecmp(input_buffer->buffer, "insert", 6) == 0 ){
        statement->type = STATEMENT_INSERT;
        int args_parsed = sscanf(input_buffer->buffer, "%*s %d %s %s", &(statement->row_to_insert.id), statement->row_to_insert.username, statement->row_to_insert.email);
        if (args_parsed < 3){
               return PREPARE_UNRECOGNIZED_STATEMENT;
          }

        return PREPARE_SUCCESS;
   }
   if(strncasecmp(input_buffer->buffer, "select", 6) == 0 ){
        statement->type = STATEMENT_SELECT;
        return PREPARE_SUCCESS;
   }
   return PREPARE_UNRECOGNIZED_STATEMENT;
}

ExecuteResult execute_insert(Statement *statement, Table *table){
     /*
     Helper function to execute insert statement (insertion of a row)
     Params: statement - pointer to the prepared statement
             table - pointer to the table where data should be inserted
     */
     if(table->num_rows >= TABLE_MAX_ROWS){
          return EXECUTE_TABLE_FULL;
     }
     Row* row_to_insert = &(statement->row_to_insert);
     serialize_row(row_to_insert, row_slot(table, table->num_rows));
     table->num_rows += 1;
     return EXECUTE_SUCCESS;


}
ExecuteResult execute_select(Statement *statement, Table *table){
     /*
     Helper function to execute select statement (retrieval of all rows)
     Params: statement - pointer to the prepared statement
             table - pointer to the table from which data should be selected
     */
     Row row;
     for (int i = 0; i < table->num_rows; i++){
          deserialize_row(row_slot(table, i), &row);
          printf("(%d, %s, %s)\n", row.id, row.username, row.email);
     }
     return EXECUTE_SUCCESS;
}

void execute_statement(Statement *statement, Table *table){
     /*
     Executes the given prepared statement on the provided table.
     Params: statement - pointer to the prepared statement
             table - pointer to the table where the statement should be executed
     */   
     switch(statement->type){
          case(STATEMENT_INSERT):
               ExecuteResult result = execute_insert(statement, table);
               switch(result){
                    case(EXECUTE_SUCCESS):
                         printf("Inserted.\n");
                         break;
                    case(EXECUTE_TABLE_FULL):
                         printf("Error: Table full.\n");
                         break;
               }
               break;
          case(STATEMENT_SELECT):
               ExecuteResult select_result = execute_select(statement, table);
               if(select_result == EXECUTE_TABLE_FULL){
                    printf("Error: Table full.\n");
               }
               
               break;
          
               
     }

}