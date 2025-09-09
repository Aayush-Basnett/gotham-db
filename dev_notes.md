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
