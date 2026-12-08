#define _CRT_SECURE_NO_WARNINGS
#define PI 3.141592653589793
#define EPS 0.000001
#define ERROR 1.0e308
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

double Y(double x);
double V(double x);
void result(int n, double x, int menu);
void graph(double y);

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    int menu, n, i, k, type;
    double a, b, h, x;

    while (1)
    {
        printf("\nПодзадача 1\n");
        printf("1 - Вычислить Y(x)\n");
        printf("2 - Вычислить V(x)\n");
        printf("3 - Табулировать Y(x)\n");
        printf("4 - Табулировать V(x)\n");
        printf("5 - Построить график\n");

        printf("\nПодзадача 2\n");
        printf("6 - Заданный набор значений\n");
        printf("7 - Расчет 10 значений\n");
        printf("8 - Случайные значения\n");
        printf("9 - Выход\n");

        printf("Выберите действие: ");

        if (scanf("%d", &menu) != 1)
            return 1;

        if (menu == 9)
            break;

        if (menu < 1 || menu > 9)
            continue;

        // Выбор функции
        if (menu == 1 || menu == 3)
            n = 1;
        else if (menu == 2 || menu == 4)
            n = 2;
        else
        {
            printf("1 - Y(x), 2 - V(x): ");
            if (scanf("%d", &n) != 1)
                return 1;
            if (n != 1 && n != 2)
                continue;
        }

        // Вычисление одного значения
        if (menu == 1 || menu == 2)
        {
            printf("Введите x: ");

            if (scanf("%lf", &x) != 1)
                return 1;

            result(n, x, menu);
        }

        // Табулирование и график
        else if (menu >= 3 && menu <= 5)
        {
            printf("Введите a, b, h: ");

            if (scanf("%lf%lf%lf", &a, &b, &h) != 3)
                return 1;

            if (!isfinite(a) || !isfinite(b) ||
                !isfinite(h) || a > b || h <= 0 ||
                fabs(a) > 1000000 ||
                fabs(b) > 1000000 ||
                (b - a) / h > 10000 ||
                (a < b && a + h == a))
            {
                printf("Ошибка параметров\n");
                continue;
            }

            printf("1 - (a,b)\n");
            printf("2 - [a,b)\n");
            printf("3 - (a,b]\n");
            printf("4 - [a,b]\n");
            printf("Тип интервала: ");

            if (scanf("%d", &type) != 1)
                return 1;

            if (type < 1 || type > 4)
                continue;

            if (menu == 5)
                printf("\nГрафик функции\n");
            else
                printf("\n     x          f(x)\n");

            for (i = 0; i <= (b - a) / h + EPS; i++)
            {
                x = a + i * h;

                if (i > 0 && fabs(x - b) <= h * EPS)
                    x = b;

                if (x > b)
                    break;

                if ((type == 1 || type == 3) && x == a)
                    continue;

                if ((type == 1 || type == 2) && x == b)
                    continue;

                result(n, x, menu);
            }
        }

        // Заданный набор значений
        else if (menu == 6)
        {
            printf("Количество значений: ");

            if (scanf("%d", &k) != 1)
                return 1;

            if (k <= 0 || k > 10000)
                continue;

            for (i = 0; i < k; i++)
            {
                printf("Введите x: ");

                if (scanf("%lf", &x) != 1)
                    return 1;

                result(n, x, menu);
            }
        }

        // Расчет 10 значений
        else if (menu == 7)
        {
            printf("Введите начало и шаг: ");

            if (scanf("%lf%lf", &a, &h) != 2)
                return 1;

            if (!isfinite(a) || !isfinite(h) ||
                h <= 0 || fabs(a) > 1000000 ||
                h > 1000000 || a + h == a)
                continue;

            printf("\n     x          f(x)\n");

            for (i = 0; i < 10; i++)
            {
                x = a + i * h;
                result(n, x, menu);
            }
        }

        // Случайные значения
        else if (menu == 8)
        {
            printf("Введите a, b и количество: ");

            if (scanf("%lf%lf%d", &a, &b, &k) != 3)
                return 1;

            if (!isfinite(a) || !isfinite(b) ||
                fabs(a) > 1000000 ||
                fabs(b) > 1000000 ||
                a >= b || k <= 0 || k > 10000)
                continue;

            printf("\n     x          f(x)\n");

            for (i = 0; i < k; i++)
            {
                x = a + (b - a) *
                    (rand() + 1.0) / (RAND_MAX + 2.0);

                if (x <= a || x >= b)
                {
                    printf("Недостаточная точность\n");
                    break;
                }

                result(n, x, menu);
            }
        }
    }

    return 0;
}

// Функция Y(x)
double Y(double x)
{
    double y;

    if (!isfinite(x) || x <= 0 ||
        x > 1000000 || fabs(cos(x)) < EPS)
        return ERROR;

    y = (0.8 * pow(tan(x), 2) + 1) /
        (pow(x, -1.0 / 8) + PI / 4);

    if (!isfinite(y))
        return ERROR;

    return y;
}

// Функция V(x)
double V(double x)
{
    double y, z;

    if (!isfinite(x) || x < -700 || x > 1000000)
        return ERROR;

    if (x == 2)
    {
        z = sin(3 * x) - 3 * x;

        if (fabs(z) < EPS)
            return ERROR;

        y = (cos(3 * x) + pow(x, 3)) / z;
    }
    else if (x > 2)
    {
        y = pow(sin(x), 2) + sqrt(x * x + 2);
    }
    else
    {
        z = fabs(atan(x) - exp(-x));

        if (z < EPS)
            return ERROR;

        y = pow(x, 3) * pow(log2(z), 3);
    }

    if (!isfinite(y))
        return ERROR;

    return y;
}

// Вычисление и вывод результата
void result(int n, double x, int menu)
{
    double y;

    if (n == 1)
        y = Y(x);
    else
        y = V(x);

    printf("%8.3lf ", x);

    if (y == ERROR)
        printf("Не определена");
    else if (menu == 5)
        graph(y);
    else
        printf("%10.4lf", y);

    printf("\n");
}

// Построение графика
void graph(double y)
{
    int i, k;

    k = (int)fmin(fabs(y), 30);

    if (y < 0)
    {
        for (i = 0; i < 30 - k; i++)
            printf(" ");

        for (i = 0; i < k; i++)
            printf("*");

        printf("|");
    }
    else
    {
        printf("%30s|", "");

        for (i = 0; i < k; i++)
            printf("*");
    }
}
