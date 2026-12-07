#include <stdio.h>
#include <stdlib.h>

#include "leap.h"

static int parse_int(const char *text, int *out)
{
    char *end = NULL;
    long value = strtol(text, &end, 10);
    if (end == text || *end != '\0' || value < 1 || value > 9999)
        return 0;
    *out = (int)value;
    return 1;
}

static void usage(const char *prog)
{
    fprintf(stderr, "usage: %s <year> [month day]\n", prog);
}

int main(int argc, char **argv)
{
    if (argc != 2 && argc != 4) {
        usage(argv[0]);
        return 2;
    }

    int year = 0;
    if (!parse_int(argv[1], &year)) {
        fprintf(stderr, "error: year must be an integer in 1..9999\n");
        return 2;
    }

    if (argc == 2) {
        printf("%d is %sa leap year\n", year, leap_is_leap(year) ? "" : "not ");
        return 0;
    }

    int month = 0;
    int day = 0;
    if (!parse_int(argv[2], &month) || !parse_int(argv[3], &day)) {
        fprintf(stderr, "error: month and day must be integers in 1..9999\n");
        return 2;
    }

    int doy = leap_day_of_year(year, month, day);
    if (doy == 0) {
        fprintf(stderr, "error: %04d-%02d-%02d is not a valid date\n", year, month, day);
        return 2;
    }

    printf("%04d-%02d-%02d is day %d of %d\n", year, month, day, doy, year);
    return 0;
}
