#ifndef STATEMENT_H
#define STATEMENT_H
#include "repl.h"
#include "types.h"
#include "table.h"   

PrepareResult prepare_statement(InputBuffer* input_buffer, Statement* statement);
void execute_statement(Statement* statement, Table* table);

#endif
