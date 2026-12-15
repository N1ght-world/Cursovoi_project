#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.141592653589793

typedef double (*TFun)(double);

double func_Y(double x); // Вычисляет Y(x); возвращает значение функции.
double func_V(double x); // Вычисляет кусочную V(x); возвращает значение нужной ветви.
double rand_double(double a, double b); // Генерирует аргумент между a и b для случайных испытаний.
TFun select_func(); // Выбирает Y или V; возвращает указатель либо NULL при ошибке.
int check(TFun f, double x); // Проверяет допустимость x для f; возвращает 1 или 0.
int result(TFun f, double x); // Вычисляет и выводит f(x); возвращает число успешных точек (0 или 1).
int t_rez(TFun f, double a, double b, double h, int type, double scale); // Строит таблицу или график; возвращает число успешных точек.
int graph(double y, double scale); // Выводит строку графика с учётом знака и масштаба; возвращает число звёздочек.

int main()
{
    setlocale(LC_CTYPE, "ru_RU.UTF-8");
    srand((unsigned int)time(NULL));

    int menu = 0, type = 0, n = 0, i, count;
    double x = 0, a = 0, b = 0, h = 0, scale = 0;
    TFun f;

    puts("КУРСОВОЙ ПРОЕКТ");
    puts("Вычисление и табулирование функций");
    puts("Комаров Даниил, бИД-261, вариант 12");

    while (1)
    {
        puts("\nY(x) = (0.8*tan(x)^2 + 1)/(x^(-1/8) + PI/4)");
        puts("V(x):");
        puts("x = 2: (cos(3*x) + x^3)/(sin(3*x) - 3*x)");
        puts("x > 2: sin(x)^2 + sqrt(x^2 + 2)");
        puts("x < 2: x^3*ln(|atan(x)-exp(-x)|)/ln(1.5)");

        puts("\nПодзадача 1");
        puts("1 - Вычислить Y(x)");
        puts("2 - Вычислить V(x)");
        puts("3 - Табулировать Y(x)");
        puts("4 - Табулировать V(x)");
        puts("5 - Построить график");

        puts("\nПодзадача 2");
        puts("6 - Заданный набор значений");
        puts("7 - Вычислить 10 значений с заданным шагом");
        puts("8 - Вычислить случайные значения");
        puts("9 - Завершить работу");

        printf("Выберите пункт: ");
        scanf("%d", &menu);

        switch (menu)
        {
        case 1:
            printf("Введите x: ");
            scanf("%lf", &x);

            count = result(func_Y, x);
            printf("Вычислено точек: %d\n", count);
            break;

        case 2:
            printf("Введите x: ");
            scanf("%lf", &x);

            count = result(func_V, x);
            printf("Вычислено точек: %d\n", count);
            break;

        case 3:
            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            if (a >= b || h <= 0 || h - h != 0 ||
                (b - a) - (b - a) != 0 ||
                a + h <= a || (b - a) / h > 1000000)
            {
                puts("Неверные границы или шаг!");
                break;
            }

            puts("1 - (a, b)");
            puts("2 - [a, b)");
            puts("3 - (a, b]");
            puts("4 - [a, b]");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            if (type < 1 || type > 4)
            {
                puts("Неверный тип промежутка!");
                break;
            }

            count = t_rez(func_Y, a, b, h, type, 0);
            printf("Количество точек таблицы: %d\n", count);
            break;

        case 4:
            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            if (a >= b || h <= 0 || h - h != 0 ||
                (b - a) - (b - a) != 0 ||
                a + h <= a || (b - a) / h > 1000000)
            {
                puts("Неверные границы или шаг!");
                break;
            }

            puts("1 - (a, b)");
            puts("2 - [a, b)");
            puts("3 - (a, b]");
            puts("4 - [a, b]");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            if (type < 1 || type > 4)
            {
                puts("Неверный тип промежутка!");
                break;
            }

            count = t_rez(func_V, a, b, h, type, 0);
            printf("Количество точек таблицы: %d\n", count);
            break;

        case 5:
            f = select_func();

            if (f == NULL)
                break;

            printf("Введите начало промежутка: ");
            scanf("%lf", &a);

            printf("Введите конец промежутка: ");
            scanf("%lf", &b);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            if (a >= b || h <= 0 || h - h != 0 ||
                (b - a) - (b - a) != 0 ||
                a + h <= a || (b - a) / h > 1000000)
            {
                puts("Неверные границы или шаг!");
                break;
            }

            puts("1 - (a, b)");
            puts("2 - [a, b)");
            puts("3 - (a, b]");
            puts("4 - [a, b]");

            printf("Выберите тип промежутка: ");
            scanf("%d", &type);

            if (type < 1 || type > 4)
            {
                puts("Неверный тип промежутка!");
                break;
            }

            printf("Введите масштаб: ");
            scanf("%lf", &scale);

            if (scale <= 0 || scale - scale != 0)
            {
                puts("Неверный масштаб!");
                break;
            }

            count = t_rez(f, a, b, h, type, scale);
            printf("Количество точек графика: %d\n", count);
            break;

        case 6:
            f = select_func();

            if (f == NULL)
                break;

            printf("Введите количество значений: ");
            scanf("%d", &n);

            if (n <= 0)
            {
                puts("Неверное количество значений!");
                break;
            }

            count = 0;

            for (i = 0; i < n; i++)
            {
                printf("Введите x: ");
                scanf("%lf", &x);

                count += result(f, x);
            }

            printf("Вычислено точек: %d\n", count);
            break;

        case 7:
            f = select_func();

            if (f == NULL)
                break;

            printf("Введите начальное значение: ");
            scanf("%lf", &a);

            printf("Введите шаг: ");
            scanf("%lf", &h);

            if (h <= 0 || h - h != 0 || a - a != 0)
            {
                puts("Неверные параметры!");
                break;
            }

            count = 0;

            for (i = 0; i < 10; i++)
                count += result(f, a + i * h);

            printf("Вычислено точек: %d\n", count);
            break;

        case 8:
            f = select_func();

            if (f == NULL)
                break;

            printf("Введите границы и количество значений: ");
            scanf("%lf%lf%d", &a, &b, &n);

            if (a >= b || n <= 0 ||
                (b - a) - (b - a) != 0)
            {
                puts("Неверные параметры!");
                break;
            }

            count = 0;

            for (i = 0; i < n; i++)
            {
                x = rand_double(a, b);

                if (x > a && x < b)
                    count += result(f, x);
                else
                    puts("Не получена внутренняя точка!");
            }

            printf("Вычислено точек: %d\n", count);
            break;

        case 9:
            puts("Работа программы завершена.");
            return 0;

        default:
            puts("Неверный пункт меню!");
            break;
        }
    }
}

// Вычисление функции Y(x)
double func_Y(double x)
{
    return (0.8 * pow(tan(x), 2) + 1) / (pow(x, -1.0 / 8) + PI / 4);
}

// Вычисление функции V(x)
double func_V(double x)
{
    if (fabs(x - 2) < 0.000001)
    {
        x = 2;

        return (cos(3 * x) + pow(x, 3)) / (sin(3 * x) - 3 * x);
    }
    else if (x > 2)
        return pow(sin(x), 2) + sqrt(x * x + 2);
    else
        return pow(x, 3) * log(fabs(atan(x) - exp(-x))) / log(1.5);
}

// Выбор функции
TFun select_func()
{
    int func = 0;

    puts("1 - Y(x)");
    puts("2 - V(x)");

    printf("Выберите функцию: ");
    scanf("%d", &func);

    if (func == 1)
        return func_Y;

    if (func == 2)
        return func_V;

    puts("Неверный выбор функции!");
    return NULL;
}

// Проверка области допустимых значений
int check(TFun f, double x)
{
    if (x - x != 0)
        return 0;

    if (f == func_Y)
    {
        if (x <= 0 || fabs(cos(x)) < 0.000001)
            return 0;
    }

    if (f == func_V && x < 2 &&
        fabs(x - 2) >= 0.000001)
    {
        if (fabs(atan(x) - exp(-x)) < 0.000001)
            return 0;
    }

    return 1;
}

// Вычисление и вывод результата
int result(TFun f, double x)
{
    double y;

    if (check(f, x) == 0)
    {
        printf("%.5lf\tФункция не определена\n", x);
        return 0;
    }

    y = f(x);

    if (y - y != 0)
    {
        printf("%.5lf\tОшибка вычисления\n", x);
        return 0;
    }

    printf("%.5lf\t%.5lf\n", x, y);

    return 1;
}

// Табулирование и построение графика
int t_rez(TFun f, double a, double b, double h, int type, double scale)
{
    int i, count = 0, stars = 0;
    double x, y, e = h * 0.000001;

    if (e > 0.000001)
        e = 0.000001;

    if (type == 1 || type == 3)
        i = 1;
    else
        i = 0;

    puts("x\t\ty");

    for (; i <= 1000001; i++)
    {
        x = a + i * h;

        if (x - x != 0 || x > b + e)
            break;

        if ((type == 1 || type == 2) && x >= b - e)
            break;

        if (fabs(x - b) <= e)
            x = b;

        if (scale == 0)
            count += result(f, x);

        else if (check(f, x) == 1)
        {
            y = f(x);

            if (y - y == 0)
            {
                printf("%12.5lf %12.5lf ", x, y);

                stars += graph(y, scale);
                count++;
            }
            else
                printf("%.5lf\tОшибка вычисления\n", x);
        }
        else
            printf("%.5lf\tФункция не определена\n", x);

        if (x >= b)
            break;
    }

    if (scale > 0)
        printf("Количество звёздочек: %d\n", stars);

    return count;
}

// Построение строки графика
int graph(double y, double scale)
{
    int i, k;

    if (fabs(y) / scale >= 30)
        k = 30;
    else
        k = (int)(fabs(y) / scale + 0.5);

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
        for (i = 0; i < 30; i++)
            printf(" ");

        printf("|");

        for (i = 0; i < k; i++)
            printf("*");
    }

    printf("\n");

    return k;
}

// Генерация случайного числа
double rand_double(double a, double b)
{
    return a + (b - a) * ((rand() + 1.0) / (RAND_MAX + 2.0));
}
