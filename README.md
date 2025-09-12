# Gotham Database project 😈🦇🦇🦇
Simple database system built in C for portfolio and practice, inspired by **Build your own X** repo 

### Part 1: Basic REPL implemented:
    -> just listen to input

    What we did?
        * Input buffer struct created
        * read_input reads user and file commands one by one
        * implemented basic memory management by calling free
        * some test cases implemented


### Part 2: Meta commands, SQL-ish statements and mini VM implemented:
    -> classify input into commands/statements, prep them, and send to a stub executor.
    First let's expand on our goal, in this stage we will split the program to 2 different parts. Doing so will keep the program cleaner and more scalable.

    * The front-end: its job will be to figure out what the line means and turn it into a structured thing that the computer can act on. And the result is a small struct(Statement). We will execute commands starting with '.' aka meta commands as well. 

    * The back-end: its job will be to take care of the logical part like insertion of row, reading rows etc. It shall take the structured Statement from above and output whatever the action produces. 

    What we did?
        * metaCommands for .exit and .help implemented 
        * Skeletal Structure implemented for implementing commands, not functional yet but can take  and acknowledge commands
        * main infinite loop in main.c implemented
        * surface level testing completed 
        * implemented run.sh script to automate the execution.

### Part 3: Insertion and printing of rows, residence only in memory, support of single hardcoded table implemented:
    -> Our program now must be able to support insertion of single row and printing of all rows.
    * Insert: take user input, parse it into a row, serialize it into memory pages.
    * Select: iterate over rows, deserialize, print them back
    A table will be a new struct introduced that stores rows in pages to simulate how real DB map memory/disk.
    This is the structure:
        TABLE
        |---PAGE 0
            |---row 0
            |---row 1
            |---row...
        |---Page 1
            |---row 0
            |---row 1
            |---row...
        |---Page ...
            |...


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

    SQL stores B-tree for fast lookups but for now that's too complicated so we will stick to something simpler and maybe integrate that functionality later on. for this part we'll use an Array of Arrays. We'll refer the outer array as a "page" where multiple rows are stored. The page grows as the number of data does to preserve memory. Again, this will only be a temporary measure as sticking to this structure will result in much slower lookup O(n) time complexity. However, we have set an arbitrary limit on the number of pages as we can store but later on, we will remove the cap.

    Each row is serialized(turning a struct into flat sequence of bytes in memory) so it can be stored and transmitted. easily.

    What we did?
        * stdin prepared and converted into digestible chunks then stored in Statement(prepared statement).
        * Rows structure implemented such that such that it gets stored through serialization as a single chunk of memory
        * Table structure implemented storing  a arbitrary limit on max number of pages and a fixed number of rows implemented in each page
        * A lookup strategy (row_slot) returning the pointer to a specific row in a given table implemented.
        * insertion of prepared statement into rows for the current table implemented.
        * Selecting/printing of all rows in the current table also implemented. 
        * Very minor manual test ensuring there's no major bugs completed


### Part 4: Major Testing and Bug identification
    Now we simulate a program tester, I have decided to use bash for this and since i have designed my program to take both stdin and input files unlike the original design, i will be piping test files into my runtests.sh program
    Essentially, this program will take input file, compare it to the expected file and if theres any deviation then throw a message stating what went wrong.
    This is how I designed the structure of my test code
    *** Warning:: Nerd section incoming ***
    Each tests will be divided into categories and each categories get a unique code. Example for testing "insert" and "select" they get categorized into number 1, meaning every testCat1 file will only deal with testing "insert" and "select". This allows me to keep the test cases scalable and unique. Each test file has comments on the first few lines to indicate what behavior is being tested, it is identified by "# statement"

    #### Growth of my test cases
    Each test13 simply means its test 3 of the category 1, similarly test128 means its the 28th test file that belongs to category 1
    At the end of the file, different code and the categories they represent will be provided.
    *** Nerd section over and out***
    
    What i wish to test:
    We'll only focus on insert and select testing for now, testing will be first basic tests with expected inputs, incorrect format, edge cases.
    For the first few tests (expected input, incorrect format) the program passed the tests. But I noticed that it is unable to handle edge cases as I didn't account for overflow when writing the program. When input is longer than buffer size it overflows into the memory and corrupts the next field. Example when username exceeds 32 chars, the overflowing chars corrupts the next field (email) and overwrites the provided email field. This bug can be detrimental if ignored so I modified the way this is handled.
    Also, a flaw that i have noticed from my testing is when the int max capacity limit is exceeded(2147483647) the program overwrites the int to -1 but since we already handle -ve numbers, in this stage this flaw can be overlooked and I will fix it after I make some additional modifications. Complete stress test has not been implemented yet as the program is still limited in functionality for this testing to prove to be meaningful.
    So overall:

    What we did?
        * Created a proper hierarchical system for categorizing and handling inputs.
        * Written a automated bash script that runs all the test as per what tester wishes to test.
        * Tested the basic single expected input
        * Tested multiple expected inputs
        * Tested unexpected/incorrectly-formatted inputs
        * Tested edge/boundary inputs(cases where input limit is exactly and exceeds allocated limit).

# Part 5: Persisting the records by saving them into the file
    So far, the input inserted into the program is not saved into any file so as soon as program is terminated, all the data is lost which makes our program unusable practically so we ought to do this as currently the program is only a over-engineered data parser.
    We have serialized rows into page-sized memory blocks. So, the goal is to write those blocks of memory to a single file then read that file next time the program is used.
    For this we'll set up a "pager". Pager will manage the pages as it'll know about both file on disk and page cache.

    Firstly, when we start the DB we want it to take a ".db" file and check whether it exists or no.
    Say we pass ./gothamdb mydb.db
        if it doesn't already exist=> create one
        if it does exist=> Pager notes how big it is, (so that it knows how many rows are already stored).
        Now for abstraction process, pager stores the pages, and each page is initialized to NULL so that they can be allocated on demand.
    Secondly, getting a page:
    when we wish to insert or read a row it needs a page. If a certain page number is already in memory then we simply return it, if not then we allocate some memory for the page and and keep it blank.
    Then, we store all of the user inputs into a "cache" exactly same way we have been doing so far. But after the user  decides to terminate the program through .exit we loop through all non-NULL pages and write the  4kb pages into the ".db file" to store the data permanently. Then all the occupied cache storage is also cleared. 
    So, even post termination
    We could've easily simulated everything by directly storing the rows onto the '.db file' in fact it would probably have been a better approach but doing so it would not be practical to implement B-trees thus the program wouldn't be 
    efficient and scalable. 

    What we did?

    * Implemented a Pager abstraction that manages both the .db file on disk and in-memory cache of pages.
    * implemented a functionality such that if requested page exists then return it and if not then allocate storage for it.
    * Modified insertion and selection such that the rows live inside Pager managed pages instead of of Table directly
    * Implemented termination strategy such that during termination all the data from cache is saved to the .db file and freed out the memory. 
    * Implemented minor test cases to verify whether data is stored during post termination or not.
    * Modified existing automated bash scripts such that it handles permanent memory storage.
    
    

## Test Categories
    * Code 1: test "insert" and "select"
    


## How to run?
    method 1:
        ```bash
        ./run.sh
    method 2:
        ```bash
        make
        cd bin
        ./gothamdb

