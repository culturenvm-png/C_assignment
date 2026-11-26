#include "student.h"

float student_average(const Student *s)
{
    float sum = 0;
    for (int i = 0; i < NUM_SCORES; i++) sum += s->scores[i];
    return sum / NUM_SCORES;
}

char grade_for(float avg)
{
    if (avg >= 80) return 'A';
    if (avg >= 70) return 'B';
    if (avg >= 60) return 'C';
    if (avg >= 50) return 'D';
    return 'F';
}
