#include <stdio.h>

int *frequency(int a[], int n, int count[])
{
    for (int i = 0; i < n; i++)
    {
        count[i] = 0;

        for (int j = 0; j < n; j++)
        {
            if (a[i] == a[j])
                count[i]++;
        }
    }

    return count;
}

int main()
{
    int a[] = {2, 5, 2, 7, 5, 2, 9, 7, 2, 5};
    int n = sizeof(a) / sizeof(a[0]);
    int result[n];

    int *freq = frequency(a, n, result);

    printf("Варіант 10. Завдання 1.10\n");

    printf("Початковий масив: ");

    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);

    printf("\nМасив частот:     ");

    for (int i = 0; i < n; i++)
        printf("%d ", freq[i]);

    printf("\nЧисло | Частота\n");

    for (int i = 0; i < n; i++)
    {
        int j = 0;

        while (j < i && a[j] != a[i])
            j++;

        if (j == i)
            printf("%5d | %d\n", a[i], freq[i]);
    }

    return 0;
}