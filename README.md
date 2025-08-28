# Gotham Databse project 😈🦇🦇🦇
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

        -metaCommands for .exit and and .help implemented 
        -Skeletal Structure implemented for implementing commands, not functional yet but can take  and acknowledge commands
        -main infinite loop in main.c implemented
        -surface level testing completed 

## How to run?
    ```bash
    make
    cd bin
    ./gothamdb

