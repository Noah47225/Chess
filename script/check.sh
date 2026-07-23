#!/bin/bash

set -e

echo "=== Formatting code ==="

find . \( -name "*.cpp" -o -name "*.hpp" -o -name "*.h" \) \
    -not -path "./build/*" \
    -exec clang-format -i {} +

echo "=== Configuring project ==="

cmake -S . -B build

echo "=== Building project ==="

cmake --build build

echo "=== Running clang-tidy ==="

for file in $(find src -name "*.cpp"); do
    echo "Checking $file"
    clang-tidy -p build "$file"
done
echo "Done!"