#include <stdio.h>

int main()
{
    int m = 3, n = 5;

    static int a[3][5] = {
        {3, 7, 12, 21, 5},
        {14, 8, 28, 9, 35},
        {6, 11, 18, 4, 15}
    };

    printf("Варіант 10. Завдання 2. Статична матриця\n");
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

    return 0;
}