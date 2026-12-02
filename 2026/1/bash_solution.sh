#!/usr/bin/env sh

input_file="$(dirname "$0")/input_1"
sorted_ids=$(sort "$input_file" | uniq -c | sort -rn | awk '{print $2}')

echo "$sorted_ids" | head -n 3 | awk 'BEGIN{p=1} {p*=$1} END{print p}'
echo "$sorted_ids" | tail -n 3 | awk 'BEGIN{p=1} {p*=$1} END{print p}'

