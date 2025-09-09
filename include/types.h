#ifndef TYPE_H
#define TYPE_H
#define COLUMN_USERNAME_SIZE 32 //limit username to 32 chars
#define COLUMN_EMAIL_SIZE 255 //limit email to 255 chars
#include "rows.h"

typedef struct {
    int id;
    char username[COLUMN_USERNAME_SIZE + 1]; //+1 for null terminator
    char email[COLUMN_EMAIL_SIZE + 1];
} Row;

typedef enum {
    META_COMMAND_SUCCESS,
    META_COMMAND_UNRECOGNIZED_COMMAND
  } MetaCommandResult;
  
typedef enum { PREPARE_SUCCESS, PREPARE_UNRECOGNIZED_STATEMENT, PREPARE_STRING_TOO_LONG , PREPARE_NEGATIVE_ID}  PrepareResult;

typedef enum { EXECUTE_SUCCESS, EXECUTE_TABLE_FULL } ExecuteResult;

typedef enum {
    STATEMENT_INSERT,
    STATEMENT_SELECT
} StatementType;

// Struct for a prepared statement

typedef struct {
    StatementType type;
    Row row_to_insert; //only used by insert statement
} Statement;

#endif