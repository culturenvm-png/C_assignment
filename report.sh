#!/bin/bash
# Reads the exported CSV and prints class average, top student and
# the number of students below the pass mark.
# Usage: ./report.sh [csvfile] [passmark]   (defaults: students.csv, 50)

CSV="${1:-students.csv}"
PASS="${2:-50}"

if [ ! -f "$CSV" ]; then
    echo "Error: '$CSV' not found. Export it from the program first." >&2
    exit 1
fi

awk -F, -v pass="$PASS" '
NR == 1 { next }                       # skip header
{
    n++
    sum += $6
    if (n == 1 || $6 > max) { max = $6; top = $2; topid = $1 }
    if ($6 < pass) below++
}
END {
    if (n == 0) { print "No student records in file."; exit }
    printf "Students:            %d\n", n
    printf "Class average:       %.2f\n", sum / n
    printf "Highest scorer:      %s (ID %s) with %.2f\n", top, topid, max
    printf "Below pass mark (%s): %d\n", pass, below + 0
}' "$CSV"
