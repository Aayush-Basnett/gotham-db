#include "table.h"
#include "rows.h"
#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <sys/stat.h>    



Pager* pager_open(const char* filename){
    /*
    Opens the database file and initializes a Pager structure to manage it.
    Params: filename - the name of the database file to open
    Return: pointer to the initialized Pager structure
    */
   int fd = open(filename, O_RDWR | O_CREAT, S_IWUSR | S_IRUSR); //open file for read/write, create if it doesn't exist
   if (fd == -1){
        printf("Unable to open file\n");
        exit(EXIT_FAILURE);
   }
   off_t file_length = lseek(fd, 0, SEEK_END); //get the length of the file, i.e literally the size of the file in bytes
   //Remember we've serialized each row into exactly 4(id) + 32(username) + 255(email) bytes for storage.
     //So if we have a file of size 291 bytes, we know we have exactly one row stored in it.
   Pager* pager = malloc(sizeof(Pager));
   pager->file_descriptor = fd;
   pager->file_length = file_length;
   for (int i = 0; i < TABLE_MAX_PAGES; i++){
        pager->pages[i] = NULL; //initialize all page pointers to NULL
   }
   return pager;

}
Table* db_open(const char* filename){
     /*
     Opens the database file and initializes a Table structure to manage it.
     Params: filename - the name of the database file to open
     Return: Table structure
     */
     Pager* pager = pager_open(filename);
     Table* table = malloc(sizeof(Table));
     table->pager = pager;
     table->num_rows = pager->file_length / ROW_SIZE; //calculate number of rows based on file length
     return table; 
     
}



void* get_page(Pager* pager, uint32_t page_num){
    /*
    Retrieves a page from the pager, loading it from disk if necessary.
    Params: pager - pointer to the pager managing the pages
            page_num - the page number to retrieve
    Return: pointer to the requested page
    */
   if (page_num >= TABLE_MAX_PAGES){
        printf("Tried to fetch page number out of bounds. %d > %d\n", page_num, TABLE_MAX_PAGES);
        exit(EXIT_FAILURE);
   }
   if (pager->pages[page_num] == NULL){
        //page not in memory, need to load it from disk
        void* page = malloc(PAGE_SIZE); //allocate memory for the page
        uint32_t num_pages = pager->file_length / PAGE_SIZE; //calculate number of full pages in file
        if (pager->file_length % PAGE_SIZE){ //if there's a partial page, count it as well
             num_pages += 1;
        }
        if (page_num < num_pages){ //if the requested page is within the range of pages in the file
             lseek(pager->file_descriptor, page_num * PAGE_SIZE, SEEK_SET); //move file cursor to the start of the requested page
             ssize_t bytes_read = read(pager->file_descriptor, page, PAGE_SIZE); //read the page data into memory
             if (bytes_read == -1){
                  printf("Error reading file\n");
                  exit(EXIT_FAILURE);
             }
        }
        pager->pages[page_num] = page; //store the loaded page in the pager's pages array
   }
   return pager->pages[page_num]; //return pointer to the requested page

}
void pager_flush(Pager* pager, uint32_t page_num, uint32_t size){
    /*
    Writes a page back to the database file on disk.
    Params: pager - pointer to the pager managing the pages
            page_num - the page number to flush to disk
    */
   if (pager->pages[page_num] == NULL){
        printf("Tried to flush null page\n");
        exit(EXIT_FAILURE);
   }
   off_t offset = page_num * PAGE_SIZE; //calculate the byte offset in the file for the page
   if(lseek(pager->file_descriptor, offset, SEEK_SET)==-1){
        perror("lseek\n");
          exit(EXIT_FAILURE);
   } //move file cursor to the correct position
   ssize_t bytes_written = write(pager->file_descriptor, pager->pages[page_num], size); //write the page data to disk
   if (bytes_written == -1){
        perror("Error writing to file\n");
        exit(EXIT_FAILURE);
   }

}
void db_close(Table* table){
    /*
    Closes the database, flushing all pages to disk and freeing memory.
    Params: table - pointer to the table to be closed
    */
   Pager* pager = table->pager;
   uint32_t num_full_pages = table->num_rows / ROWS_PER_PAGE; //calculate number of full pages based on number of rows
   for (uint32_t i = 0; i < num_full_pages; i++){
        if (pager->pages[i] == NULL){
             continue; //if page is not loaded in memory, skip it
        }
        pager_flush(pager, i, PAGE_SIZE); //flush each full page to disk
   }
   //there may be a partial page to write to the end of the file
   uint32_t num_additional_rows = table->num_rows % ROWS_PER_PAGE; //calculate number of rows in the partial page
   if (num_additional_rows > 0){
        uint32_t page_num = num_full_pages; //the partial page is the next page after the full pages
        if (pager->pages[page_num] != NULL){
             pager_flush(pager, page_num, num_additional_rows * ROW_SIZE); //flush the partial page to disk if it's loaded in memory
        }
   }
   for (int i = 0; i < TABLE_MAX_PAGES; i++){
        if (pager->pages[i] != NULL){
             free(pager->pages[i]); //free each allocated page
             pager->pages[i] = NULL;
        }
   }
   close(pager->file_descriptor); //close the file descriptor
   free(pager); //free the pager structure
   free(table); //free the table structure

}

void* row_slot(Table* table, uint32_t row_num){
    /*
    Given a table and a row number, returns a pointer to the memory location where that row is stored.
    Params: table - pointer to the table
            row_num - the row number to locate
    Return: pointer to the memory location of the specified row
    */
   uint32_t page_num = row_num / ROWS_PER_PAGE; //determine which page the row is on
   void* page = get_page(table->pager, page_num); //fetch the page from the pager
   uint32_t row_offset = row_num % ROWS_PER_PAGE; //determine the offset within the page
   uint32_t byte_offset = row_offset * ROW_SIZE; //calculate byte offset within the page
   return (char*)page + byte_offset; //return pointer to the specific row within the page
}