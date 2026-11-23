#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <locale.h>

#define EPSILON 1e-9

// Монотонная функция Y(x)
double y_function(double x) {
    if (x <= 0 || fabs(x) < EPSILON) {
        printf("Ошибка! Аргумент должен быть положительным.\n");
        return NAN;
    }

    double numerator = pow(0.8, sqrt(x) + 1) - x;
    double denominator = pow(x, 3) + x + 4;

    return numerator / denominator;
}

// Кусочная функция f(x)
double f_new(double x) {
    if (x == 2) {
        return (cos(3 * x) + pow(x, 3)) / (sin(3 * x) - 3 * x);
    }
    else if (x > 2) {
        return sin(x) * sin(x) + sqrt(x * x + 2);
    }
    else { // x < 2
        double arg = fabs(atan(x) - exp(-x));
        double log2_arg = log(arg) / log(2);
        return pow(x, 3) * pow(log2_arg, 3);
    }
}

void tabulate(double (*func)(double), double a, double b, double step, const char* name) {
    printf("\nТабуляция функции %s на [%.4f, %.4f] с шагом %.4f\n", name, a, b, step);
    printf("--------------------\n");
    printf("| %10s | %10s |\n", "X", "Значение");
    printf("--------------------\n");

    double x = a;
    double eps = 1e-12;
    while (x <= b + eps) {
        double result = func(x);
        if (!isnan(result)) {
            printf("| %10.4f | %10.4f |\n", x, result);
        }
        x += step;
    }
    printf("--------------------\n");
}

int main() {
    setlocale(LC_ALL, "ru_RU.UTF-8");
    int choice;
    double a, b, step;

    // Интерфейс А: Выбор функции
    printf("Выберите функцию:\n"
        "[1] Монотонная функция Y(x)\n"
        "[2] Кусочная функция f(x)\n");
    scanf("%d", &choice);

    while (choice != 1 && choice != 2) {
        printf("Неверный выбор. Повторите ввод: ");
        scanf("%d", &choice);
    }

    // Интерфейс Б: Задание шага и интервала табуляции
    printf("\nЗадайте границы интервала и шаг табуляции:\n");
    printf("Левая граница (a): ");
    scanf("%lf", &a);
    printf("Правая граница (b): ");
    scanf("%lf", &b);
    printf("Шаг (h): ");
    scanf("%lf", &step);

    if (a > b) {
        double temp = a;
        a = b;
        b = temp;
    }

    if (choice == 1) {
        tabulate(y_function, a, b, step, "Y(x)");
    }
    else {
        tabulate(f_new, a, b, step, "f(x)");
    }
    return 0;
}
