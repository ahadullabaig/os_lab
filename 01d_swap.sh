#!/bin/bash
read -p "Enter two numbers: " a b
echo "Before swap: a=$a b=$b"
t=$a
a=$b
b=$t
echo "After swap:  a=$a b=$b"
