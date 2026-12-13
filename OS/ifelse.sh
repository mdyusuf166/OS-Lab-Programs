#!/bin/bash

read -p "Enter your score (0-100): " score

if [ "$score" -ge 80 ]; then
    echo "Grade: A+"
elif [ "$score" -ge 60 ]; then
    echo "Grade: Pass"
else
    echo "Grade: Fail"
fi