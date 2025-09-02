# Gotham Database project 😈🦇🦇🦇
Simple database system built in C for portfolio and practice, inspired by **Build your own X** repo 

Part 1: Basic REPL implemented:
    -> just listen to input

    What we did?
        -Input buffer struct created
        -read_input reads user and file commands one by one
        -implemented basic memory management by calling free
        -some test cases implemented


Part 2: Meta commands, SQL-ish statements and mini VM implemented:
    -> classify input into commands/statements, prep them, and send to a stub executor.
    First let's expand on our goal, in this stage we will split the program to 2 different parts. Doing so will keep the program cleaner and more scalable.

    * The front-end: its job will be to figure out what the line means and turn it into a structured thing that the computer can act on. And the result is a small struct(Statement). We will execute commands starting with '.' aka meta commands as well. 

    * The back-end: its job will be to take care of the logical part like insertion of row, reading rows etc. It shall take the structured Statement from above and output whatever the action produces. 

    What we did?
        -metaCommands for .exit and .help implemented 
        -Skeletal Structure implemented for implementing commands, not functional yet but can take  and acknowledge commands
        -main infinite loop in main.c implemented
        -surface level testing completed 
        -implemented run.sh script to automate the execution.

Part 3: Insertion and printing of rows, residence only in memory, support of single hardcoded table implemented:
    -> Our program now must be able to support insertion of single row and printing of all rows.
    * Insert: take user input, parse it into a row, serialize it into memory pages.
    * Select: iterate over rows, deserialize, print them back
    A table will be a new struct introduced that stores rows in pages to simulate how real DB map memory/disk.

    Following is my program expectation
        ```bash
            ~ ./db
        db > insert 1 cstack foo@bar.com
        Executed.
        db > insert 2 bob bob@example.com
        Executed.
        db > select
        (1, cstack, foo@bar.com)
        (2, bob, bob@example.com)
        Executed.
        db > insert foo bar 1
        Syntax error. Could not parse statement.
        db > .exit
        ~
        ```

    SQL stores B-tree for fast lookups but for now that's too complicated so we will stick to something simpler and maybe integrate that functionality later on. for this part we'll use an Array of Arrays. We'll refer the outer array as a "page" where multiple rows are stored. The page grows as the number of data does to preserve memory. 

    Each row is serialized(turning a struct into flat sequence of bytes in memory) so it can be stored and transmitted. easily.

    What we did?
        -stdin prepared and converted into digestible chunks then stored in Statement(prepared statement).
        -Rows structure implemented such that such that it gets stored through serialization as a single chunk of memory
        -Table structure implemented storing  a arbitrary limit on max number of pages and a fixed number of rows implemented in each page
        -A lookup strategy (row_slot) returning the pointer to a specific row in a given table implemented.
        -insertion of prepared statement into rows for the current table implemented.
        -Selecting/printing of all rows in the current table also implemented. 
        -Very minor manual test ensuring there's no major bugs completed


Part 4: Major Testing and Bug identification
    In progress

## How to run?
    method 1:
        ```bash
        ./run.sh
    method 2:
        ```bash
        make
        cd bin
        ./gothamdb

