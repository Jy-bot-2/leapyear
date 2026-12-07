#include <stdio.h>

#include "leap.h"

static int failures = 0;

static void check_leap(int year, int want)
{
    int got = leap_is_leap(year);
    if (got != want) {
        printf("FAIL leap_is_leap(%d): want %d, got %d\n", year, want, got);
        failures++;
    }
}

static void check_doy(int year, int month, int day, int want)
{
    int got = leap_day_of_year(year, month, day);
    if (got != want) {
        printf("FAIL leap_day_of_year(%04d, %02d, %02d): want %d, got %d\n",
               year, month, day, want, got);
        failures++;
    }
}

int main(void)
{
    /* Divisible by 4, not by 100. */
    check_leap(2024, 1);
    check_leap(1996, 1);
    check_leap(2023, 0);
    check_leap(2022, 0);

    /* Century years: leap only when divisible by 400. */
    check_leap(1900, 0);
    check_leap(2100, 0);
    check_leap(2000, 1);
    check_leap(1600, 1);
    check_leap(2400, 1);

    /* Day of year. */
    check_doy(2024, 1, 1, 1);
    check_doy(2024, 2, 29, 60);
    check_doy(2024, 3, 1, 61);
    check_doy(2024, 12, 31, 366);
    check_doy(2023, 3, 1, 60);
    check_doy(2023, 12, 31, 365);

    /* Rejected dates. */
    check_doy(2023, 2, 29, 0);
    check_doy(2024, 2, 30, 0);
    check_doy(2024, 4, 31, 0);
    check_doy(2024, 0, 10, 0);
    check_doy(2024, 13, 10, 0);
    check_doy(2024, 5, 0, 0);

    if (failures != 0) {
        printf("%d failure(s)\n", failures);
        return 1;
    }

    printf("all tests passed\n");
    return 0;
}
