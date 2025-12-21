#!/bin/bash

echo "=== Testing s21_cat ==="

# Test 1: Basic functionality
echo "Test 1: Basic cat"
echo "Hello World" > test1.txt
./src/cat/s21_cat test1.txt
echo ""

# Test 2: Number lines
echo "Test 2: Number lines (-n)"
echo -e "Line1\nLine2\nLine3" > test2.txt
./src/cat/s21_cat -n test2.txt
echo ""

# Test 3: Show ends
echo "Test 3: Show ends (-E)"
./src/cat/s21_cat -E test2.txt
echo ""

# Cleanup
rm -f test1.txt test2.txt
echo "Tests completed"