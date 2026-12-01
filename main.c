#define _CRT_SECURE_NO_DEPRECATE
#include <stdio.h>
#include <locale.h>
#include <math.h>

double fa(double x);
double fb(double x);
double sin_n(double x, int N);
double sin_eps(double x, double eps);
double cos_n(double x, int N);
double cos_eps(double x, double eps);

int main() {
    setlocale(LC_CTYPE, "RUS");
    double x, eps, value, sum;
    int N, choice;

    // Задание 1
    printf("Введите x:\n");
    scanf("%lf", &x);
    printf("fa(x)=%lf , fb(x)=%lf\n", fa(x), fb(x));
    printf("произведение: %lf, разность квадратов: %lf, удвоенная сумма: %lf\n",
           fa(x) * fb(x), fa(x) * fa(x) - fb(x) * fb(x), 2 * (fa(x) + fb(x)));
    // меню
    do {
        printf("1 — fa(x)\n2 — fb(x)\n3 — произведение\n");
        printf("4 — разность квадратов\n5 — удвоенная сумма\n6 — ввести новое x\n");
        printf("0 — выход\nВыберите пункт меню:\n");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("fa(x)=%lf\n", fa(x));
            break;
        case 2:
            printf("fb(x)=%lf\n", fb(x));
            break;
        case 3:
            printf("произведение: %lf\n", fa(x) * fb(x));
            break;
        case 4:
            printf("разность квадратов: %lf\n", fa(x) * fa(x) - fb(x) * fb(x));
            break;
        case 5:
            printf("удвоенная сумма: %lf\n", 2 * (fa(x) + fb(x)));
            break;
        case 6:
            printf("Введите новое x:\n");
            scanf("%lf", &x);
            break;
        case 0:
            break;
        default:
            printf("Нет такого пункта\n");
        }
    } while (choice != 0);

    // Задание 2
    printf("Введите x:\n");
    scanf("%lf", &x);
    printf("Введите количество членов ряда N (от 1 до 30):\n");
    scanf("%d", &N);
    if (N < 1 || N > 30) {
        printf("N должно быть от 1 до 30\n");
        return 0;
    }
    printf("Введите точность eps:\n");
    scanf("%lf", &eps);
    if (eps <= 0) {
        printf("Точность должна быть положительной\n");
        return 0;
    }

    value = sin(x);
    printf("sin(x) = %.8lf\n", value);
    printf("  N |   sin_N  | отклонение\n");
    for (int n = 1; n <= N; n++) {
        sum = sin_n(x, n);
        printf("%3d | %8.4lf | %+.4e\n", n, sum, sum - value);
    }
    sum = sin_eps(x, eps);
    printf("sin_eps = %.8lf, отклонение = %+.4e\n", sum, sum - value);

    // Задание 2, вариант 3 (cos x)
    printf("Введите x:\n");
    scanf("%lf", &x);
    printf("Введите количество членов ряда N (от 1 до 30):\n");
    scanf("%d", &N);
    if (N < 1 || N > 30) {
        printf("N должно быть от 1 до 30\n");
        return 0;
    }
    printf("Введите точность eps:\n");
    scanf("%lf", &eps);
    if (eps <= 0) {
        printf("Точность должна быть положительной\n");
        return 0;
    }

    value = cos(x);
    printf("cos(x) = %.8lf\n", value);
    printf("  N |   cos_N  | отклонение\n");
    for (int n = 1; n <= N; n++) {
        sum = cos_n(x, n);
        printf("%3d | %8.4lf | %+.4e\n", n, sum, sum - value);
    }
    sum = cos_eps(x, eps);
    printf("cos_eps = %.8lf, отклонение = %+.4e\n", sum, sum - value);

    return 0;
}

double fa(double x) {
    double y;
    if (x <= 3)
        y = x * x - 3 * x + 9;
    else
        y = 1 / (x * x * x + 3);
    return y;
}

double fb(double x) {
    return x * exp(sin(x * x));
}

double sin_n(double x, int N) {
    double term = x, sum = term;
    for (int n = 1; n < N; n++) {
        term = term * (-x * x) / ((2.0 * n) * (2.0 * n + 1));
        sum += term;
    }
    return sum;
}

double sin_eps(double x, double eps) {
    double term = x, sum = 0;
    int n = 1;
    while (fabs(term) >= eps) {
        sum += term;
        term = term * (-x * x) / ((2.0 * n) * (2.0 * n + 1));
        n++;
    }
    return sum;
}

double cos_n(double x, int N) {
    double term = 1, sum = term;
    for (int n = 1; n < N; n++) {
        term = term * (-x * x) / ((2.0 * n - 1) * (2.0 * n));
        sum += term;
    }
    return sum;
}

double cos_eps(double x, double eps) {
    double term = 1, sum = 0;
    int n = 1;
    while (fabs(term) >= eps) {
        sum += term;
        term = term * (-x * x) / ((2.0 * n - 1) * (2.0 * n));
        n++;
    }
    return sum;
}
