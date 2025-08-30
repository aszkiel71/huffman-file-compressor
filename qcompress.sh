#!/bin/bash

g++ -std=c++17 -I./include src/*.cpp -o qcompress

if [ $? -eq 0 ]; then
    echo "Compilation completed."
    echo "Usage: ./qcompress [options]"
    echo "Options:"
    echo " -c file    compress the input file"
    echo " -d file    decompress the input file"
    echo " -h         show this help message"
else
    echo "Compilation error"
    exit 1
fi
