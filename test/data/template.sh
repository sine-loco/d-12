#!/bin/bash

# for dirs:
# test
# \--data
#   \--<task-name>
#
# files in <task-name> dir:
# * <task-name>.sh      launches the check with executable (full path <project-root>/build/<task-name>)
# * <task-name>-i-N     invalid input data 
# * <task-name>-v-N     valid input data 
#
# outputs into 
# test
# \--data
#   \--<task-name>
#     \--out


CURRENT_DIR=$(pwd)
task_name="${CURRENT_DIR##*/}"
echo "$task_name"

P="$CURRENT_DIR/out"
mkdir -p "$P"

for input_file in $task_name-*; do
    #echo "OK: $input_file"
    #[ -e "$input_file" ] || continue
    clean_name="${input_file#./}"
    
    output_file="${P}/${clean_name}.out"
    touch "$output_file"
    #echo "OK: $output_file"

    cat "$clean_name" | ./../../../build/$task_name > "$output_file"
done