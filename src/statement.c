#include <types.h>
#include <strings.h>
#include "repl.h"
#include "table.h"
#include "statement.h"
#include "rows.h"
#include <string.h>

void trim_newline(char* str){
    /*
    Utility function to trim newline character from the end of a string, if present.
    */
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n'){
        str[len - 1] = '\0';
    }
}
int is_all_digits(const char* str){
    /*
    Utility function to check if a string contains only digits
    */
    if (*str == '-') str++;        // skip optional leading minus
    if (*str == '\0') return 0;    // just "-" is invalid
    for (int i = 0; str[i] != '\0'; i++){
        if (str[i] < '0' || str[i] > '9'){
            return 0; //false
        }
    }
    return 1; //true
}

PrepareResult prepare_statement(InputBuffer *input_buffer, Statement *statement){
    /*
    The SQL compiler
    */
   if(strncasecmp(input_buffer->buffer, "insert", 6) == 0 ){
          statement->type = STATEMENT_INSERT;
          trim_newline(input_buffer->buffer); //remove newline if present
          //tokenize the input to extract id, username, email
          char *keyword = strtok(input_buffer->buffer, " "); //first token is the keyword
          char *id_string = strtok(NULL, " "); //second token is the id
          char *username = strtok(NULL, " "); //third token is the username
          char *email = strtok(NULL, " "); //fourth token is the email
          //strtok keeps an internal static pointer to track the current position in the string being tokenized
          //so we can keep calling strtok with NULL to get the next token
          if (id_string == NULL || username == NULL || email == NULL){
               return PREPARE_UNRECOGNIZED_STATEMENT; //not enough arguments
          }
          if(!is_all_digits(id_string)){
               return PREPARE_UNRECOGNIZED_STATEMENT; //id is not a number
          }
          int id = atoi(id_string); //convert id string to integer, eg "123" to 123
          if(id < 0){
               return PREPARE_NEGATIVE_ID; //id must be positive
          }
               

          if(strlen(username) > COLUMN_USERNAME_SIZE){
               return PREPARE_STRING_TOO_LONG;
          }
          if(strlen(email) > COLUMN_EMAIL_SIZE){
               return PREPARE_STRING_TOO_LONG;
          }
          statement->row_to_insert.id = id;
          strcpy(statement->row_to_insert.username, username);
          strcpy(statement->row_to_insert.email, email);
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