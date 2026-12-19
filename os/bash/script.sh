#!/bin/bash

# echo "Script: $0"
# echo "First argument: $1"
# echo "Argument count: $#"
# echo "All arguments: $@"

for arg in "$@"; do
    echo "Argument: $arg"
done