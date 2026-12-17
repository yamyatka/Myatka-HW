#include "orders.h"

int main()
{
    Order a[100];
    char line[256];
    int n;

    printf("Введіть кількість замовлень (1-100):\n");

    if (readLine(stdin, line) != 1 ||
        !toInt(trim(line), &n) ||
        n < 1 || n > 100)
    {
        printf("Помилка: кількість має бути від 1 до 100.\n");
        return 1;
    }

    printf("Введіть по одному запису: номер;клієнт;сума\n");

    for (int i = 0; i < n; i++)
    {
        if (readLine(stdin, line) != 1 ||
            !parse(line, &a[i]))
        {
            printf("Помилка: некоректний запис %d.\n", i + 1);
            return 1;
        }
    }

    long double avg;

    int k = selectOrders(a, n, &avg);

    printf("Середня сума: %.2Lf\n", avg);

    if (k == 0)
    {
        printf("Немає замовлень із сумою вище середньої.\n");
    }
    else
    {
        printf("Номер | Клієнт | Сума\n");

        for (int i = 0; i < k; i++)
        {
            printf("%d | %s | %.2f\n",
                   a[i].number,
                   a[i].client,
                   a[i].sum);
        }
    }

    return 0;
}