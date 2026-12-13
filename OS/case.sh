#!/bin/bash

echo "1. Show date"
echo "2. Show current folder"
echo "3. List files"
read -p "Enter your choice (1-3): " choice

case "$choice" in
    1)
        date
        ;;
    2)
        pwd
        ;;
    3)
        ls -la
        ;;
    y|Y|yes)
        echo "You can match multiple values with a pipe |"
        ;;
    [a-z])
        echo "You entered a single lowercase letter"
        ;;
    *)
        echo "Invalid choice!"
        ;;
esac