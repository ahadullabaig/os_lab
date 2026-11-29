#!/bin/bash
read -p "Enter a sentence: " -a words   # -a splits the line into an array of words

echo "Split into words:"
for w in "${words[@]}"; do
    echo "$w"
done

IFS="-"                                 # ${words[*]} joins using the first char of IFS
echo "Joined: ${words[*]}"
