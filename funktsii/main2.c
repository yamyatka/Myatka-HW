#include <stdio.h>
#include <math.h>

double f(double x)
{
    return exp(-2 * x) - 2 * x + 1;
}

double solve(int method, double eps, int *steps)
{
    double a = 0, b = 1;
    double x = 1, prev = 0;

    *steps = 0;

    while (fabs(f(x)) > eps)
    {
        double old = x;

        // Метод бісекції
        if (method == 1)
        {
            x = (a + b) / 2;

            if (f(x) > 0)
                a = x;
            else
                b = x;
        }

        // Метод простої ітерації
        else if (method == 2)
        {
            x = (exp(-2 * x) + 1) / 2;
        }

        // Метод хорд
        else if (method == 3)
        {
            x = x - f(x) * (x - a) / (f(x) - f(a));
        }

        // Метод дотичних
        else if (method == 4)
        {
            x = x - f(x) / (-2 * exp(-2 * x) - 2);
        }

        // Метод січних
        else
        {
            x = x - f(x) * (x - prev) / (f(x) - f(prev));
        }

        prev = old;
        (*steps)++;
    }

    return x;
}

int main()
{
    const char *names[] = {
        "Бісекція",
        "Ітерація",
        "Хорди   ",
        "Дотичні ",
        "Січні   "
    };

    double eps[] = {1e-2, 1e-3, 1e-4, 1e-5, 1e-6};

    printf("Варіант 10. Завдання 2\n");
    printf("f(0) = %.6f, f(1) = %.6f\n", f(0), f(1));

    printf("Метод    1e-2 1e-3 1e-4 1e-5 1e-6   x при 1e-6\n");

    for (int i = 0; i < 5; i++)
    {
        int steps;
        double x = 0;

        printf("%s", names[i]);

        for (int j = 0; j < 5; j++)
        {
            x = solve(i + 1, eps[j], &steps);
            printf("%5d", steps);
        }

        printf("   %.8f\n", x);
    }

    return 0;
}