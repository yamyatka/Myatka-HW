#include <stdio.h>
#include <stdlib.h>

int main()
{
    int m, n;

    printf("Варіант 10. Завдання 2. Динамічна матриця\n");

    printf("Кількість рядків і стовпців: ");

    if (scanf("%d %d", &m, &n) != 2 || m <= 0 || n <= 0)
        return 1;

    int (*a)[n] = calloc(m, sizeof *a);

    if (a == NULL)
        return 1;

    printf("Введіть матрицю по рядках:\n");

    for (int i = 0; i < m; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (scanf("%d", &a[i][j]) != 1)
            {
                free(a);
                return 1;
            }
        }
    }

    printf("Матриця та результати:\n");

    for (int i = 0; i < m; i++)
    {
        int k3 = 0, k7 = 0;

        printf("Рядок %d: ", i + 1);

        for (int j = 0; j < n; j++)
        {
            printf("%4d", a[i][j]);

            if (a[i][j] % 3 == 0)
                k3++;

            if (a[i][j] % 7 == 0)
                k7++;
        }

        printf("  | Кратних 3: %d | Кратних 7: %d\n", k3, k7);
    }

    free(a);

    return 0;
}