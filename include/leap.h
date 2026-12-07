#ifndef LEAP_H
#define LEAP_H

#ifdef __cplusplus
extern "C" {
#endif

/* Returns 1 when year is a leap year in the proleptic Gregorian calendar. */
int leap_is_leap(int year);

/* Returns the 1-based day of year for a valid month/day, or 0 when invalid. */
int leap_day_of_year(int year, int month, int day);

#ifdef __cplusplus
}
#endif

#endif /* LEAP_H */
