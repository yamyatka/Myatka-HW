#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

int readPair(double *x, double *y)
{
    char line[256], *p, *end;

    if (!fgets(line, sizeof(line), stdin))
        return 0;

    if (!strchr(line, '\n') && !feof(stdin))
        return 0;

    errno = 0;

    *x = strtod(line, &p);

    if (p == line || (*p != ' ' && *p != '\t'))
        return 0;

    *y = strtod(p, &end);

    if (p == end || errno)
        return 0;

    return end[strspn(end, " \t\r\n")] == '\0';
}

int calculate(double x, double y, double *z)
{
    if (!isfinite(x) || !isfinite(y) ||
        fabs(x) > 1 || fabs(y) > 1)
        return 0;

    *z = acos(x) + asin(y);

    return 1;
}

int main()
{
    double x, y, z;

    printf("Введіть x і y через пробіл:\n");

    if (!readPair(&x, &y))
    {
        printf("Помилка: введіть два дійсні числа.\n");
        return 1;
    }

    if (!calculate(x, y, &z))
    {
        printf("Помилка: x і y мають належати [-1; 1].\n");
        return 1;
    }

    printf("z = %.6f рад\n", z);

    return 0;
}