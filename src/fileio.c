#include <stdlib.h>
#include "student.h"

int fileio_append(const char *path, const Student *s)
{
    FILE *fp = fopen(path, "ab");
    if (!fp) return -1;
    size_t n = fwrite(s, sizeof(Student), 1, fp);
    fclose(fp);
    return n == 1 ? 0 : -1;
}

/* Reads every record into a malloc'd array. Missing file = zero records. */
int fileio_load(const char *path, Student **out, size_t *count)
{
    *out = NULL;
    *count = 0;
    FILE *fp = fopen(path, "rb");
    if (!fp) return 0;

    fseek(fp, 0, SEEK_END);
    long size = ftell(fp);
    rewind(fp);
    size_t n = (size > 0) ? (size_t)size / sizeof(Student) : 0;
    if (n == 0) { fclose(fp); return 0; }

    Student *arr = malloc(n * sizeof(Student));
    if (!arr) { fclose(fp); return -1; }
    size_t got = fread(arr, sizeof(Student), n, fp);
    fclose(fp);
    *out = arr;
    *count = got;
    return 0;
}

int fileio_find(const char *path, int id, Student *out)
{
    FILE *fp = fopen(path, "rb");
    if (!fp) return 0;
    Student s;
    while (fread(&s, sizeof(Student), 1, fp) == 1) {
        if (s.id == id) {
            *out = s;
            fclose(fp);
            return 1;
        }
    }
    fclose(fp);
    return 0;
}

int fileio_id_exists(const char *path, int id)
{
    Student tmp;
    return fileio_find(path, id, &tmp);
}

/* CSV: id,name,score1,score2,score3,average,grade (with header line) */
int fileio_export_csv(const char *data_path, const char *csv_path)
{
    Student *arr;
    size_t n;
    if (fileio_load(data_path, &arr, &n) != 0) return -1;

    FILE *fp = fopen(csv_path, "w");
    if (!fp) { free(arr); return -1; }
    fprintf(fp, "id,name,score1,score2,score3,average,grade\n");
    for (size_t i = 0; i < n; i++) {
        float avg = student_average(&arr[i]);
        fprintf(fp, "%d,%s,%.1f,%.1f,%.1f,%.2f,%c\n", arr[i].id, arr[i].name,
                arr[i].scores[0], arr[i].scores[1], arr[i].scores[2],
                avg, grade_for(avg));
    }
    fclose(fp);
    free(arr);
    return (int)n;
}
