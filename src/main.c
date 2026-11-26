#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "student.h"

/* Read a line safely; returns 0 on EOF. */
static int read_line(char *buf, size_t size)
{
    if (!fgets(buf, (int)size, stdin)) return 0;
    buf[strcspn(buf, "\n")] = '\0';
    return 1;
}

static int read_int(const char *prompt, int *out)
{
    char buf[64], *end;
    for (;;) {
        printf("%s", prompt);
        if (!read_line(buf, sizeof buf)) return 0;
        long v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0') { *out = (int)v; return 1; }
        printf("  Please enter a whole number.\n");
    }
}

static int read_score(const char *prompt, float *out)
{
    char buf[64], *end;
    for (;;) {
        printf("%s", prompt);
        if (!read_line(buf, sizeof buf)) return 0;
        float v = strtof(buf, &end);
        if (end != buf && *end == '\0' && v >= 0 && v <= 100) { *out = v; return 1; }
        printf("  Enter a score between 0 and 100.\n");
    }
}

static void add_student(void)
{
    Student s;
    memset(&s, 0, sizeof s);

    if (!read_int("Student ID: ", &s.id)) return;
    if (s.id <= 0) { printf("ID must be positive.\n"); return; }
    if (fileio_id_exists(DATA_FILE, s.id)) {
        printf("ID %d already exists.\n", s.id);
        return;
    }

    printf("Name: ");
    if (!read_line(s.name, sizeof s.name) || s.name[0] == '\0') {
        printf("Name cannot be empty.\n");
        return;
    }
    /* Commas would break the CSV export. */
    for (char *p = s.name; *p; p++) if (*p == ',') *p = ' ';

    for (int i = 0; i < NUM_SCORES; i++) {
        char prompt[32];
        snprintf(prompt, sizeof prompt, "Test %d score: ", i + 1);
        if (!read_score(prompt, &s.scores[i])) return;
    }

    if (fileio_append(DATA_FILE, &s) == 0) printf("Record saved.\n");
    else printf("Error: could not write %s.\n", DATA_FILE);
}

static void list_students(void)
{
    Student *arr;
    size_t n;
    if (fileio_load(DATA_FILE, &arr, &n) != 0) { printf("Error reading data.\n"); return; }
    if (n == 0) { printf("No records yet.\n"); return; }

    printf("\n%-8s %-25s %6s %6s %6s %8s %5s\n",
           "ID", "Name", "T1", "T2", "T3", "Average", "Grade");
    printf("---------------------------------------------------------------------\n");
    for (size_t i = 0; i < n; i++) {
        float avg = student_average(&arr[i]);
        printf("%-8d %-25s %6.1f %6.1f %6.1f %8.2f %5c\n", arr[i].id, arr[i].name,
               arr[i].scores[0], arr[i].scores[1], arr[i].scores[2],
               avg, grade_for(avg));
    }
    free(arr);
}

static void class_average(void)
{
    Student *arr;
    size_t n;
    if (fileio_load(DATA_FILE, &arr, &n) != 0) { printf("Error reading data.\n"); return; }
    if (n == 0) { printf("No records yet.\n"); return; }

    double total = 0;
    for (size_t i = 0; i < n; i++) total += student_average(&arr[i]);
    printf("Class average across %zu student(s): %.2f\n", n, total / n);
    free(arr);
}

static void search_student(void)
{
    int id;
    Student s;
    if (!read_int("ID to search for: ", &id)) return;
    if (!fileio_find(DATA_FILE, id, &s)) { printf("No student with ID %d.\n", id); return; }

    float avg = student_average(&s);
    printf("\nID:      %d\nName:    %s\n", s.id, s.name);
    for (int i = 0; i < NUM_SCORES; i++) printf("Test %d:  %.1f\n", i + 1, s.scores[i]);
    printf("Average: %.2f\nGrade:   %c\n", avg, grade_for(avg));
}

static void export_csv(void)
{
    int n = fileio_export_csv(DATA_FILE, CSV_FILE);
    if (n < 0) printf("Export failed.\n");
    else printf("Exported %d record(s) to %s.\n", n, CSV_FILE);
}

int main(void)
{
    int choice;
    for (;;) {
        printf("\n=== Student Records ===\n"
               "1. Add student\n2. List students\n3. Class average\n"
               "4. Search by ID\n5. Export to CSV\n0. Quit\n");
        if (!read_int("Choice: ", &choice)) break;
        switch (choice) {
            case 1: add_student();   break;
            case 2: list_students(); break;
            case 3: class_average(); break;
            case 4: search_student();break;
            case 5: export_csv();    break;
            case 0: return 0;
            default: printf("Unknown option.\n");
        }
    }
    return 0;
}
