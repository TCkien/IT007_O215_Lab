#!/bin/bash

check_string_in_file(){
local string="$1"
    local file="$2"
    
    if grep -q "$string" "$file"; then
	echo "String '$string' exist in file '$file'."
    else
	echo "String '$string' not exist in file '$file'."
    fi
}

echo "Enter a string:"
read input_string
file="text.sh"
if [ -f "$file" ]; then
	check_string_in_file "$input_string" "$file"
else
	echo "File '$file' not exist"
fi
exit 0
