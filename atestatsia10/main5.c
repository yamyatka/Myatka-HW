#include "orders.h"

int readOrders(FILE *in, Order *a)
{
    char line[256];
    int n = 0;
    int row = 0;
    int status;

    while ((status = readLine(in, line)) != 0)
    {
        row++;

        if (status < 0 || n == 100 ||
            !parse(line, &a[n]))
        {
            printf("Пропущено рядок %d: %s.\n",
                   row,
                   n == 100 ? "ліміт 100" :
                   "некоректний запис");

            continue;
        }

        n++;
    }

    return n;
}

int writeOrders(FILE *out, const Order *a, int k)
{
    for (int i = 0; i < k; i++)
    {
        if (fprintf(out, "%d;%s;%.2f\n",
                    a[i].number,
                    a[i].client,
                    a[i].sum) < 0)
            return 0;
    }

    return fprintf(out, "%d\n", k) > 0;
}

int main()
{
    Order a[100];

    FILE *in = fopen("input.txt", "r");

    if (!in)
    {
        perror("input.txt");
        return 1;
    }

    int n = readOrders(in, a);
    int error = ferror(in);

    if (fclose(in) != 0 || error)
    {
        printf("Помилка читання input.txt.\n");
        return 1;
    }

    long double avg = 0;

    int k = selectOrders(a, n, &avg);

    FILE *out = fopen("output.txt", "w");

    if (!out)
    {
        perror("output.txt");
        return 1;
    }

    int ok = writeOrders(out, a, k);

    if (fclose(out) != 0 || !ok)
    {
        printf("Помилка запису output.txt.\n");
        return 1;
    }

    if (n > 0)
        printf("Середня сума: %.2Lf\n", avg);

    if (k == 0)
        printf("Немає відібраних замовлень.\n");

    printf("Записано в output.txt: %d\n", k);

    return 0;
}