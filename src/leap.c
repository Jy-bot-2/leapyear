#include "leap.h"

static const int MONTH_DAYS[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

int leap_is_leap(int year)
{
    if (year % 4 != 0)
        return 0;
    if (year % 100 != 0)
        return 1;
    return year % 400 == 0;
}

int leap_day_of_year(int year, int month, int day)
{
    if (month < 1 || month > 12 || day < 1)
        return 0;

    int days_in_month = MONTH_DAYS[month - 1];
    if (month == 2 && leap_is_leap(year))
        days_in_month = 29;
    if (day > days_in_month)
        return 0;

    int total = day;
    for (int m = 1; m < month; m++) {
        total += MONTH_DAYS[m - 1];
        if (m == 2 && leap_is_leap(year))
            total += 1;
    }
    return total;
}
