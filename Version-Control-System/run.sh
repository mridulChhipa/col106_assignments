#!/bin/bash
set -e  # stop if any command fails

# Compile
g++ main.cpp -o main

# Run with input and output redirection
./main < input.txt > output.txt

echo "Compilation and execution finished. Output saved to output.txt"
