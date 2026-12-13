#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265

typedef double (*TFun)(double);

double func_Y(double x);
double func_V(double x);
int graph(double y);
int t_rez(TFun f, double a, double b, double h, int type);

int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    srand(time(NULL));

    int menu, type, func, n, i;
    double x, y, a, b, h;

    TFun f;

    while (1)
    {
        printf("\n1 - Вычислить Y(x)\n");
        printf("2 - Вычислить V(x)\n");
        printf("3 - Табулировать Y(x)\n");
        printf("4 - Табулировать V(x)\n");
        printf("5 - Построить график\n");

        printf("\nПодзадача 2\n");
        printf("6 - Заданный набор значений\n");
        printf("7 - Вычислить 10 значений с заданным шагом\n");
        printf("8 - Вычислить случайные значения\n");
        printf("9 - Завершить работу\n");

        printf("Выберите пункт: ");
        scanf("%d", &menu);

        switch (menu)
        {
        case 1:
            printf("Введите x: ");
            scanf("%lf", &x);

            f = func_Y;
            y = f(x);

            printf("Y(x) = %.5lf\n", y);
            break;

        case 2:
            printf("Введите x: ");
            scanf("%lf", &x);

            f = func_V;
            y = f(x);

            printf("V(x) = %.5lf\n", y);
            break;

        case 3:
            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            printf("1 - (a, b)\n");
            printf("2 - [a, b)\n");
            printf("3 - (a, b]\n");
            printf("4 - [a, b]\n");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            printf("x\tY(x)\n");

            t_rez(func_Y, a, b, h, type);

            break;

        case 4:
            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            printf("1 - (a, b)\n");
            printf("2 - [a, b)\n");
            printf("3 - (a, b]\n");
            printf("4 - [a, b]\n");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            printf("x\tV(x)\n");

            t_rez(func_V, a, b, h, type);

            break;

        case 5:
            printf("1 - График Y(x)\n");
            printf("2 - График V(x)\n");

            printf("Выберите функцию: ");
            scanf("%d", &func);

            if (func == 1)
                f = func_Y;
            else
                f = func_V;

            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            printf("1 - (a, b)\n");
            printf("2 - [a, b)\n");
            printf("3 - (a, b]\n");
            printf("4 - [a, b]\n");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            printf("x\ty\tГрафик\n");

            if (type == 1 || type == 3)
                x = a + h;
            else
                x = a;

            for (; x <= b; x += h)
            {
                if ((type == 1 || type == 2) && x >= b)
                    break;

                y = f(x);

                printf("%.5lf\t%.5lf\t", x, y);

                graph(y);
            }
            break;

        case 6:
            printf("1 - Y(x)\n");
            printf("2 - V(x)\n");

            printf("Выберите функцию: ");
            scanf("%d", &func);

            if (func == 1)
                f = func_Y;
            else
                f = func_V;

            printf("Введите количество значений: ");
            scanf("%d", &n);

            for (i = 0; i < n; i++)
            {
                printf("Введите x: ");
                scanf("%lf", &x);

                y = f(x);

                printf("%.5lf\t%.5lf\n", x, y);
            }
            break;

        case 7:
            printf("1 - Y(x)\n");
            printf("2 - V(x)\n");

            printf("Выберите функцию: ");
            scanf("%d", &func);

            if (func == 1)
                f = func_Y;
            else
                f = func_V;

            printf("Введите начальное значение аргумента: ");
            scanf("%lf", &a);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            printf("x\ty\n");

            x = a;

            for (i = 0; i < 10; i++)
            {
                y = f(x);
                printf("%.5lf\t%.5lf\n", x, y);
                x += h;
            }
            break;

        case 8:
            printf("1 - Y(x)\n");
            printf("2 - V(x)\n");

            printf("Выберите функцию: ");
            scanf("%d", &func);

            if (func == 1)
                f = func_Y;
            else
                f = func_V;

            printf("Введите начало интервала: ");
            scanf("%lf", &a);

            printf("Введите конец интервала: ");
            scanf("%lf", &b);

            printf("Введите количество значений: ");
            scanf("%d", &n);

            printf("x\ty\n");

            for (i = 0; i < n; i++)
            {
                x = a + (b - a) * (rand() + 1.0) / (RAND_MAX + 2.0);
                y = f(x);
                printf("%.5lf\t%.5lf\n", x, y);
            }
            break;

        case 9:
            return 0;
        }
    }

    return 0;
}

double func_Y(double x)
{
    double y;
    y = (0.8 * pow(tan(x), 2) + 1) / (pow(x, -1.0 / 8) + PI / 4);
    return y;
}

double func_V(double x)
{
    if (x == 2)
        return (cos(3 * x) + pow(x, 3)) / (sin(3 * x) - 3 * x);
    if (x > 2)
        return pow(sin(x), 2) + sqrt(x * x + 2);
    if (x < 2)
        return pow(x, 3) * log(fabs(atan(x) - exp(-x))) / log(1.5);

    return 0;
}

int graph(double y)
{
    int i;
    for (i = 1; i <= fabs(y); i++)
        printf("*");
    printf("\n");

    return 0;
}

int t_rez(TFun f, double a, double b, double h, int type)
{
    double x, y;
    if (type == 1 || type == 3)
        x = a + h;
    else
        x = a;
    for (; x <= b; x += h)
    {
        if ((type == 1 || type == 2) && x >= b)
            break;

        y = f(x);
        printf("%.5lf\t%.5lf\n", x, y);
    }

    return 0;
}
