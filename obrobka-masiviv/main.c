#include <stdio.h>
#include <stdlib.h>

int main()
{
    static int a[10] = {2, 4, 7, 9, 12, 15, 17, 21, 25, 36};
    static int b[10];
    int n = 10;

    printf("Варіант 10. Завдання 1. Статичний масив\n");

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

    return 0;
}