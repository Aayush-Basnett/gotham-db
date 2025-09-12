#!/bin/bash
echo "is there an existing .db file you wish to use? (y/n)"
read answer

if [ "$answer" != "${answer#[Yy]}" ] ;then
    echo "Please select the file"
    files=(*.db)
    #When no .db files exist
    if [ ${#files[@]} -eq 0 ]; then
        echo "No .db files found. Exiting."
        exit 1
    fi
    for file in "${files[@]}"; do
        echo "$file"
    done
    #Prompt user to enter a valid filename until they do so
    valid_file=false
    while [ "$valid_file" = false ]; do
        echo "Enter the filename from the above list:"
        read dbfile
        if [[ " ${files[*]} " == *" $dbfile "* ]]; then
            valid_file=true
        else
            echo "Invalid filename. Please try again."
        fi
    done
    echo "Continuing execution with $dbfile"
else
    echo "Creating a new .db file"
    echo "Name? (default: test.db)"
    read dbfile    
    dbfile="${dbfile:-test.db}"
    touch "$dbfile" #touch ensures the file exists
    echo "File: $dbfile created successfully!!!"
fi
set -e #exit if any command fails
make clean
make
./bin/gothamdb "$dbfile"

