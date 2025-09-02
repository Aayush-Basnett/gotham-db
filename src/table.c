#include "table.h"
#include "rows.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
Table* new_table(void){
    /*
    Creates a new table structure and initializes its fields.
    Params: none
    Return: pointer to the newly created table
    */
   Table* table = malloc(sizeof(Table));
   table->num_rows = 0;
   for (int i = 0; i < TABLE_MAX_PAGES; i++){
        table->pages[i] = NULL; //initialize all page pointers to NULL
   }
   return table;
}

void free_table(Table* table){
    /*
    Frees the memory allocated for the table and its pages.
    Params: table - pointer to the table to be freed
    */
   for (int i = 0; i < TABLE_MAX_PAGES; i++){
        if (table->pages[i] != NULL){
             free(table->pages[i]); //free each allocated page
        }
   }
   free(table); //free the table structure itself

}

void* row_slot(Table* table, uint32_t row_num){
    /*
    Given a table and a row number, returns a pointer to the memory location where that row is stored.
    Params: table - pointer to the table
            row_num - the row number to locate
    Return: pointer to the memory location of the specified row
    */
   uint32_t page_num = row_num / ROWS_PER_PAGE; //determine which page the row is on
   void* page = table->pages[page_num]; //get the page from the table's pages array
   if (page == NULL){
        //allocate memory only when we try to access page for first time
        page = table->pages[page_num] = malloc(PAGE_SIZE);
   }
   uint32_t row_offset = row_num % ROWS_PER_PAGE; //determine the offset within the page
   uint32_t byte_offset = row_offset * ROW_SIZE; //calculate byte offset within the page
   return (char*)page + byte_offset; //return pointer to the specific row within the page
}