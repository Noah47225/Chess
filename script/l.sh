#!/bin/bash

echo "Script started"
mkdir build
cmake -S .. -B build
cmake --build build

echo "Finished"
