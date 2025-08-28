#include <stdio.h>
#include <string.h>  

void write_to_file(const char *filename, const char *text){
    FILE *f =fopen(filename, "a");
    if (f==NULL){
        perror("fopen failed");
        return;


    }
    size_t len = strlen(text);
    size_t n = fwrite(text, 1, len, f);
    if (n != len) perror("fwrite");


    fclose(f);

}

void remove_file(const char *filename){
    if (remove(filename) != 0) {
        perror("No such file to remove");   // prints "remove: No such file or directory" etc.
    }

}

