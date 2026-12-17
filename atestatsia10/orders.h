#ifndef ORDERS_H
#define ORDERS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <errno.h>
#include <math.h>

typedef struct
{
    int number;
    char client[81];
    double sum;
} Order;

static int readLine(FILE *in, char *line)
{
    if (!fgets(line, 256, in))
        return 0;

    if (!strchr(line, '\n'))
    {
        int c = fgetc(in);

        if (c != '\n' && c != EOF)
        {
            while (c != '\n' && c != EOF)
                c = fgetc(in);

            return -1;
        }
    }

    line[strcspn(line, "\r\n")] = '\0';

    return 1;
}

static char *trim(char *s)
{
    s += strspn(s, " \t");

    size_t n = strlen(s);

    while (n && (s[n - 1] == ' ' ||
                 s[n - 1] == '\t'))
    {
        s[--n] = '\0';
    }

    return s;
}

static int toInt(char *s, int *out)
{
    char *end;

    errno = 0;

    long x = strtol(s, &end, 10);

    if (errno || s == end || *end ||
        x < INT_MIN || x > INT_MAX)
        return 0;

    *out = (int)x;

    return 1;
}

static int parse(char *line, Order *o)
{
    char *name = strchr(line, ';');

    if (!name)
        return 0;

    *name++ = '\0';

    char *amount = strchr(name, ';');

    if (!amount)
        return 0;

    *amount++ = '\0';

    name = trim(name);
    amount = trim(amount);

    if (!toInt(trim(line), &o->number))
        return 0;

    if (!*name || strlen(name) > 80)
        return 0;

    strcpy(o->client, name);

    char *end;

    errno = 0;

    o->sum = strtod(amount, &end);

    return !errno && end != amount &&
           !*end && isfinite(o->sum);
}

static int selectOrders(Order *a, int n, long double *avg)
{
    if (n == 0)
        return 0;

    long double total = 0;

    for (int i = 0; i < n; i++)
        total += a[i].sum;

    *avg = total / n;

    int k = 0;

    for (int i = 0; i < n; i++)
    {
        if (a[i].sum <= *avg)
            continue;

        Order current = a[i];
        int j = k;

        while (j > 0 && a[j - 1].sum < current.sum)
        {
            a[j] = a[j - 1];
            j--;
        }

        a[j] = current;
        k++;
    }

    return k;
}

#endif