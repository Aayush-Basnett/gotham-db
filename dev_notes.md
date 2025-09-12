# C and other program notes for GothamDB
These notes document key C concepts and design decisions used in building GothamDB.  
They serve as a quick reference for various C concepts.
### sscanf
* Similar to scanf but we can assign multiple values to multiple variables in a single line.
Consider the following example
```C
    //Input
    int main() {
    const char *input = "42 hello 3.14";
    int num;
    char word[20];
    float pi;

    int count = sscanf(input, "%d %s %f", &num, word, &pi);

    printf("Parsed %d items\n", count);
    printf("num = %d, word = %s, pi = %.2f\n", num, word, pi);
}

```
Output:
Parsed 3 items
num = 42, word = hello, pi = 3.14

### Preprocessors:
for something like
```C
    #include PI 3.14159
    //Every PI occurrence in the code gets replaced by 3.14159 before compilation
```

### Offsets
Offsets (C / Databases)

Offset = where a field starts inside a struct, measured in bytes.

Example:
```C
typedef struct {
    int id;          // 4 bytes → offset 0
    char username[32]; // starts at 4
    char email[255];   // starts at 36
} Row;
```

Used when serializing rows into raw memory:
```C
ID_OFFSET = 0

USERNAME_OFFSET = 4

EMAIL_OFFSET = 36
```
Lets you copy fields correctly with memcpy.

### Pipeline recap
```bash
A > B
#means run A and save its output in B
A < C
#means feed C as stdin to A
A > B < C
#All in all this means, feed C to A and store the output of A to B

```

Realized that this
```C
    int count = sscanf(input, "%d %s %f", &num, word, &pi);

```
is not a good idea to store user input as it leads to corrupted data so we need something smarter
That's why we'll use strtok
Demo use:
```C
#include <string.h>
#include <stdio.h>

int main() {
    char input[] = "insert 1 bob bob@example.com";

    // First call: split by space
    char *token = strtok(input, " "); 
    while (token != NULL) {
        printf("%s\n", token);
        token = strtok(NULL, " "); // keep splitting
    }
    return 0;
}

#Output:
insert
1
bob
bob@example.com

```
### file discriptor in C???
    File descriptor = an integer ID the OS gives you when you open() a file.
    Pager stores it in pager->file_descriptor.
    Every time you read(), write(), or lseek(), you pass this number → OS knows which file to act on.
    So the Pager can fetch pages from disk and flush them back using that fd.
    It’s literally just a “ticket number” for your .db file so the OS knows which file you mean.
### lseek()
```C
lseek(fd, offset, from_where)
    fd= which file
    offset= how far to move in bytes
    from_where = SEEK_SET is start of file
                SEEK_CUR is from current position
                SEEK_END is from end of the file
    
#After that read or write will happen from that position

```
    It returns how many bytes the cursor moved. so if
```C
lseek(fd, 0, SEEK_END)
```
    THis means how many bytes the cursor moved from the start of the file till the end, which in simple words is just the file size. A trick to ask file size for fd. Data-type is off_t which is signed int type. but its value is much larger than standard int to be able to store very large filesize.
