#!/bin/bash
echo "You are running test script and not the main program"
echo "do you still wish to continue? (y/n)"
read answer
if [ "$answer" != "${answer#[Yy]}" ] ;then
    echo "Continuing execution"
else
    echo "Exiting"
    exit 1
fi
echo "Which test would you like to run?"
echo "1. Basic insertion and printing of rows"
read testnum

case $testnum in
    1) 
    echo "Running test 1"
    testdir="tests/testCat1"
    ;;
    *) echo "Invalid test number. Exiting."; exit 1;;
esac

set -e #exit if any command fails

make clean
make
failures=0
# Loop through all test files in the category
for infile in "$testdir"/*.in; do
    testname=$(basename "$infile" .in)
    expected="$testdir/$testname.expected"
    outfile="$testdir/$testname.out"

    echo "🦇 Running $testname..."
    ./bin/gothamdb < "$infile" > "$outfile"
    if diff -q "$outfile" "$expected"; then
        echo "$testname passed"
    else
        echo "$testname failed"
        diff "$outfile" "$expected"
        failures=$((failures + 1))
    fi
done

if [ $failures -eq 0 ]; then
    echo "All tests passed!"
else
    echo "$failures test(s) failed."
fi