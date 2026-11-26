#ifndef STUDENT_H
#define STUDENT_H

#include <stdio.h>

#define NAME_LEN 50
#define NUM_SCORES 3
#define DATA_FILE "students.dat"
#define CSV_FILE "students.csv"
#define PASS_MARK 50.0f

/* One fixed-size record in the binary data file. */
typedef struct {
    int id;
    char name[NAME_LEN];
    float scores[NUM_SCORES];
} Student;

/* fileio.c: data and file I/O */
int  fileio_append(const char *path, const Student *s);
int  fileio_load(const char *path, Student **out, size_t *count);
int  fileio_id_exists(const char *path, int id);
int  fileio_find(const char *path, int id, Student *out);
int  fileio_export_csv(const char *data_path, const char *csv_path);

/* logic.c: calculations */
float student_average(const Student *s);
char  grade_for(float avg);

#endif
