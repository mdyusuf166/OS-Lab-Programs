#!/bin/bash

# 1. Fixed list of items
for fruit in apple banana mango; do
    echo "Fruit: $fruit"
done

# 2. Fixed number range (start..end) and custom step (start..end..step)
for i in {1..5}; do
    echo "Count: $i"
done

for i in {0..10..2}; do
    echo "Even: $i"
done

# 3. C-style loop (ALWAYS use this when the limit is a variable!)
n=5
for (( i=1; i<=n; i++ )); do
    echo "Step $i of $n"
done

# 4. Loop over files matching a pattern
for file in *.txt; do
    [ -e "$file" ] || continue   # Skip if no .txt files exist
    echo "Processing: $file"
done