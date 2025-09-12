#!/bin/bash
echo "You are running the test script (not the main program)."
echo "Do you still wish to continue? (y/n)"
read answer
if [[ "$answer" != [Yy]* ]]; then
    echo "Exiting."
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
    *)
        echo "Invalid test number. Exiting."
        exit 1
        ;;
esac

set -e  # exit if any command fails
make clean
make

failures=0

# Loop through all .in test files in the category
for infile in "$testdir"/*.in; do
    testname=$(basename "$infile" .in)
    expected="$testdir/$testname.expected"
    outfile="$testdir/$testname.out"
    dbfile="$testdir/$testname.db"

    echo "🦇 Running $testname..."
    rm -f "$dbfile"  # ensure fresh DB for each test

    # Run gothamdb with this test input
    ./bin/gothamdb "$dbfile" < "$infile" > "$outfile" || true

    # Compare outputs
    if diff -q "$outfile" "$expected" >/dev/null; then
        echo "$testname passed"
    else
        echo "$testname failed"
        diff "$outfile" "$expected"
        failures=$((failures + 1))
    fi

    rm -f "$dbfile" "$outfile"  # cleanup after test
done

if [ $failures -eq 0 ]; then
    echo "All tests passed!"
else
    echo "$failures test(s) failed."
fi
