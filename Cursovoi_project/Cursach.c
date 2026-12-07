#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define PI 3.14159265
#define EPS 0.000001
#define ERROR 1.0e308

double Y(double x);
double V(double x);
void graph(double y);

int main()
{
    setlocale(LC_ALL, "Rus");
    int n, i;
    double a, b, h, x, y;

    printf("1 - Y(x)\n2 - V(x)\n");
    printf("Выберите функцию: ");
    if (scanf("%d", &n) != 1 || n < 1 || n > 2)
    {
        printf("Ошибка выбора функции\n");
        return 1;
    }
    printf("Введите начало интервала: ");
    if (scanf("%lf", &a) != 1) return 1;
    printf("Введите конец интервала: ");
    if (scanf("%lf", &b) != 1) return 1;
    printf("Введите шаг: ");
    if (scanf("%lf", &h) != 1) return 1;

    // Проверка исходных данных
    if (!isfinite(a) || !isfinite(b) || !isfinite(h) ||
        a > b || h <= 0 || (b - a) / h > 10000)
    {
        printf("Ошибка ввода интервала или шага\n");
        return 1;
    }
    printf("\nТаблица значений функции\n");
    printf("     x          f(x)\n");
    for (i = 0; i <= (b - a) / h + EPS; i++)
    {
        x = a + i * h;
        if (n == 1) y = Y(x);
        else y = V(x);
        if (y == ERROR)
            printf("%8.3lf   Не определена\n", x);
        else
            printf("%8.3lf   %10.4lf\n", x, y);
    }
    printf("\nГрафик функции:\n");
    for (i = 0; i <= (b - a) / h + EPS; i++)
    {
        x = a + i * h;
        if (n == 1) y = Y(x);
        else y = V(x);
        printf("%8.3lf |", x);
        graph(y);
        printf("\n");
    }
    return 0;
}

double Y(double x)
{
    double y;
    if (!isfinite(x) || x <= 0 || fabs(cos(x)) < EPS)
        return ERROR;
    y = (0.8 * pow(tan(x), 2) + 1) /
        (pow(x, -1.0 / 8) + PI / 4);
    if (!isfinite(y)) return ERROR;
    return y;
}

double V(double x)
{
    double y, z;
    if (!isfinite(x)) return ERROR;
    if (fabs(x - 2) < EPS)
    {
        z = sin(3 * x) - 3 * x;
        if (fabs(z) < EPS) return ERROR;
        y = (cos(3 * x) + pow(x, 3)) / z;
    }
    else if (x > 2)
        y = pow(sin(x), 2) + sqrt(x * x + 2);
    else
    {
        z = fabs(atan(x) - exp(-x));
        if (z < EPS || !isfinite(z)) return ERROR;
        y = pow(x, 3) * log(z) / log(1.5);
    }
    if (!isfinite(y)) return ERROR;
    return y;
}

void graph(double y)
{
    int i, k;
    if (y == ERROR)
    {
        printf("Не определена");
        return;
    }
    k = (int)fmin(fabs(y), 50);
    for (i = 0; i < k; i++)
        printf("*");
}
