#include <stdio.h>
#include <stdlib.h>

int main()
{
    int n;

    printf("Варіант 10. Завдання 1. Динамічний масив\n");

    printf("Кількість елементів: ");

    if (scanf("%d", &n) != 1 || n <= 0)
        return 1;

    int *a = calloc(n, sizeof(int));
    int *b = calloc(n, sizeof(int));

    if (a == NULL || b == NULL)
    {
        free(a);
        free(b);
        return 1;
    }

    printf("Введіть натуральні числа:");

    for (int i = 0; i < n; i++)
    {
        if (scanf("%d", &a[i]) != 1 || a[i] < 1)
        {
            free(a);
            free(b);
            return 1;
        }
    }

    for (int i = 0; i < n; i++)
    {
        b[i] = a[i];

        for (int d = 2; d <= a[i] / d; d++)
        {
            if (a[i] % d == 0)
            {
                b[i] = a[i] / d;
                break;
            }
        }
    }

    printf("Початковий масив: ");

    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\nНовий масив: ");

    for (int i = 0; i < n; i++)
        printf("%d ", b[i]);

    printf("\n");

    free(a);
    free(b);

    return 0;
}