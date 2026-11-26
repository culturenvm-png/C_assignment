# Student Records System

A C program that stores student records in a binary file, plus Unix shell tools
that back up the data and produce a text report from an exported CSV.

## Files
| File | Purpose |
|---|---|
| `src/student.h` | Struct definition and function declarations |
| `src/fileio.c` | Binary file read/write/search and CSV export |
| `src/logic.c` | Average and letter-grade calculations |
| `src/main.c` | Menu loop and user input |
| `Makefile` | Builds with `gcc -Wall -Wextra` |
| `backup.sh` | Timestamped backup of `students.dat` |
| `report.sh` | AWK report from `students.csv` |
| `students.dat`, `students.csv` | Sample data and its export |

## Build
    make          # builds ./students
    make clean    # removes build output

## Run
    ./students
Menu: 1 Add, 2 List (with average and grade), 3 Class average, 4 Search by ID,
5 Export to `students.csv`, 0 Quit. Data is stored in `students.dat` in the
current directory.

Grades: A >= 80, B >= 70, C >= 60, D >= 50, F below 50.

## Shell tools
    ./backup.sh              # copies students.dat to backups/students_YYYYMMDD_HHMMSS.dat
    ./report.sh              # reads students.csv; prints class average, top student, count below pass mark
    ./report.sh students.csv 60   # optional custom pass mark (default 50)

Typical workflow: run `./students`, add records, choose 5 to export, then run
`./report.sh` and `./backup.sh`.

## Data format
Each record in `students.dat` is a fixed-size `Student` struct (`int id`,
`char name[50]`, `float scores[3]`) appended with `fwrite`. The binary file is
not portable between machines with different struct padding or endianness.
The CSV has the header `id,name,score1,score2,score3,average,grade`.

## Group roles
| Member | Area |
|---|---|
| Member 1 | Struct and file I/O (`student.h`, `fileio.c`) |
| Member 2 | Menu and features (`main.c`, `logic.c`) |
| Member 3 | Makefile, `backup.sh`, `report.sh` |
| Member 4 | Sample data, README, git coordination |
