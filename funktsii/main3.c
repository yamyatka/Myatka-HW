#include <stdio.h>
#include <math.h>

double f(double x)
{
    return 1.0 / (4 + x * x);
}

double integral(double (*func)(double), int n, int method)
{
    double a = 2;
    double b = 2 * sqrt(3.0);

    double h = (b - a) / n;
    double sum = 0;

    for (int i = 0; i < n; i++)
    {
        double x = a + i * h;
        double y = x + h;
        double m = (x + y) / 2;

        // Ліві прямокутники
        if (method == 1)
            sum += func(x);

        // Праві прямокутники
        else if (method == 2)
            sum += func(y);

        // Центральні прямокутники
        else if (method == 3)
            sum += func(m);

        // Метод трапецій
        else if (method == 4)
            sum += (func(x) + func(y)) / 2;

        // Метод парабол
        else
            sum += (func(x) + 4 * func(m) + func(y)) / 6;
    }

    return h * sum;
}

int main()
{
    const char *names[] = {
        "Ліві    ",
        "Праві   ",
        "Середні ",
        "Трапеції",
        "Параболи"
    };

    double eps = 1e-5;
    double exact = acos(-1.0) / 24;

    printf("Варіант 10. Завдання 3. Точність 1e-5\n");
    printf("Точне значення = %.10f\n", exact);

    printf("Метод         n   Інтеграл       Похибка\n");

    for (int i = 0; i < 5; i++)
    {
        int n = 2;
        double prev;
        double s = integral(f, n, i + 1);

        do
        {
            prev = s;
            n *= 2;

            s = integral(f, n, i + 1);

        } while (fabs(s - prev) > eps);

        printf("%s%7d   %.10f   %.3e\n",
               names[i], n, s, fabs(s - exact));
    }

    return 0;
}