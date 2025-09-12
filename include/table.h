#ifndef TABLE_H
#define TABLE_H
#include <stdint.h>
#define TABLE_MAX_PAGES 100
#define PAGE_SIZE 4096
#define ROWS_PER_PAGE (PAGE_SIZE / ROW_SIZE)
#define TABLE_MAX_ROWS (ROWS_PER_PAGE * TABLE_MAX_PAGES)

typedef struct {
    int file_descriptor;
    uint32_t file_length;
    void* pages[TABLE_MAX_PAGES];
} Pager;

typedef struct {
    Pager* pager;
    uint32_t num_rows;
} Table;

Pager*  pager_open(const char* filename);
void*   get_page(Pager*, uint32_t);
void    pager_flush(Pager*, uint32_t, uint32_t);
Table*  db_open(const char* filename);
void    db_close(Table* table);
void*   row_slot(Table*, uint32_t);


#endif