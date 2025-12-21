#!/bin/bash

echo "=== Testing s21_grep ==="

# Test 1: Basic functionality
echo "Test 1: Basic grep"
echo -e "apple\nbanana\norange\npineapple" > test1.txt
./src/grep/s21_grep "apple" test1.txt
echo ""

# Test 2: Case insensitive
echo "Test 2: Case insensitive (-i)"
./src/grep/s21_grep -i "APPLE" test1.txt
echo ""

# Test 3: Count matches
echo "Test 3: Count matches (-c)"
./src/grep/s21_grep -c "apple" test1.txt
echo ""

# Test 4: Line numbers
echo "Test 4: Line numbers (-n)"
./src/grep/s21_grep -n "apple" test1.txt
echo ""

# Cleanup
rm -f test1.txt
echo "Tests completed"