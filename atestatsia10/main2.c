#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

int readInt(int *value)
{
    char token[32], *end;

    if (scanf("%31s", token) != 1)
        return 0;

    int c = getchar();

    if (c != EOF && !isspace(c))
        return 0;

    errno = 0;

    long v = strtol(token, &end, 10);

    if (*end || errno || v < INT_MIN || v > INT_MAX)
        return 0;

    *value = (int)v;

    return 1;
}

void printArray(const int *a, int n)
{
    for (const int *p = a; p < a + n; p++)
    {
        printf("%d ", *p);
    }

    printf("\n");
}

void reversePart(int *a, int n)
{
    int *min = a;
    int *max = a;

    for (int *p = a + 1; p < a + n; p++)
    {
        if (*p < *min)
            min = p;

        if (*p > *max)
            max = p;
    }

    int *left = min < max ? min : max;
    int *right = min < max ? max : min;

    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;

        left++;
        right--;
    }
}

int main()
{
    int a[100], n;

    printf("Введіть n (1-100):\n");

    if (!readInt(&n) || n < 1 || n > 100)
    {
        printf("Помилка: n має бути від 1 до 100.\n");
        return 1;
    }

    printf("Введіть %d цілих чисел:\n", n);

    for (int i = 0; i < n; i++)
    {
        if (!readInt(a + i))
        {
            printf("Помилка введення елемента.\n");
            return 1;
        }
    }

    printf("До:    ");
    printArray(a, n);

    reversePart(a, n);

    printf("Після: ");
    printArray(a, n);

    return 0;
}