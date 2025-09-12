#ifndef META_COMMANDS_H
#define META_COMMANDS_H
#include "types.h"
#include "repl.h"
#include "table.h"

MetaCommandResult do_meta_command(InputBuffer* input_buffer, Table* table);
#endif
