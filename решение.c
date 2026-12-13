#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <math.h>
#include <time.h>

#define MAX1 20
#define N2 7
#define ROWS3 2
#define COLS3 22

int zap1(int a[MAX1][MAX1], int rows, int cols);
double minstroka(int a[MAX1][MAX1], int cols, int r);
double maxstolbec(int a[MAX1][MAX1], int rows, int c);
int poiskdiag(int a[MAX1][MAX1], int rows, int cols, int val);

int zap2(int b[N2][N2], int n);
int transp(int src[N2][N2], int dst[N2][N2], int n);
int knenul(int b[N2][N2], int n);
int parystr(int b[N2][N2], int n);
int parystolb(int b[N2][N2], int n);
int maxkoord(int b[N2][N2], int n, int* rmax, int* cmax);

int zap_football(int match[ROWS3][COLS3], int r, int c);
int calculate_points(int match[ROWS3][COLS3], int c);

int main()
{
    int choice, i, j;
    int a[MAX1][MAX1];
    int rows, cols, r, c, diagidx;
    int val;

    int b[N2][N2];
    int bt[N2][N2];
    int pstr, pstolb, maxv, rmax, cmax;

    int match[ROWS3][COLS3];

    setlocale(LC_CTYPE, "RUS");
    srand((unsigned int)time(NULL));

    do
    {
        printf("\n===== ЛАБОРАТОРНАЯ РАБОТА 15 =====\n");
        printf("1 - Задание 1 (Статический массив)\n");
        printf("2 - Задание 2 (Массив 7x7 и транспонирование)\n");
        printf("3 - ДЗ (Вариант 21: Футбольные очки)\n");
        printf("0 - Выход\n");
        printf("Выберите пункт: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }

        switch (choice)
        {
        case 1:
            printf("\nВведите строки и столбцы (1..%d): ", MAX1);
            scanf("%d %d", &rows, &cols);

            if (rows < 1 || rows > MAX1 || cols < 1 || cols > MAX1)
            {
                printf("Ошибка: неверная размерность\n");
                break;
            }

            zap1(a, rows, cols);

            printf("\nТаблица массива:\n     ");
            for (j = 0; j < cols; j++)
            {
                printf("%6d ", j);
            }
            printf("\n");
            for (i = 0; i < rows; i++)
            {
                printf("%3d |", i);
                for (j = 0; j < cols; j++)
                {
                    printf("%6d ", a[i][j]);
                }
                printf("\n");
            }

            printf("\nПравый нижний угол a[%d][%d] = %d\n", rows - 1, cols - 1, a[rows - 1][cols - 1]);
            printf("Левый верхний угол a[0][0] = %d\n", a[0][0]);
            printf("Левый нижний угол a[%d][0] = %d\n", rows - 1, a[rows - 1][0]);
            printf("Правый верхний угол a[0][%d] = %d\n", cols - 1, a[0][cols - 1]);

            printf("Введите строку для минимума (0..%d): ", rows - 1);
            scanf("%d", &r);
            if (r < 0 || r >= rows) printf("Ошибка: неверный индекс строки\n");
            else printf("Минимум в строке %d: %.2lf\n", r, minstroka(a, cols, r));

            printf("Введите столбец для максимума (0..%d): ", cols - 1);
            scanf("%d", &c);
            if (c < 0 || c >= cols) printf("Ошибка: неверный индекс столбца\n");
            else printf("Максимум в столбце %d: %.2lf\n", c, maxstolbec(a, rows, c));

            printf("Введите значение для поиска на диагонали: ");
            scanf("%d", &val);
            diagidx = poiskdiag(a, rows, cols, val);
            if (diagidx == -1) printf("Значение %d на диагонали не найдено\n", val);
            else printf("Найдено на позиции a[%d][%d]\n", diagidx, diagidx);
            break;

        case 2:
            zap2(b, N2);
            transp(b, bt, N2);

            printf("\nИсходный массив %dx%d:\n", N2, N2);
            for (i = 0; i < N2; i++)
            {
                for (j = 0; j < N2; j++) printf("%4d ", b[i][j]);
                printf("\n");
            }

            printf("\nТранспонированный массив %dx%d:\n", N2, N2);
            for (i = 0; i < N2; i++)
            {
                for (j = 0; j < N2; j++) printf("%4d ", bt[i][j]);
                printf("\n");
            }

            printf("\nНенулевых в первой строке: %d\n", knenul(b, N2));

            pstr = parystr(b, N2);
            pstolb = parystolb(b, N2);
            printf("Пары одинаковых соседей:\n");
            printf("  в одной строке:           %d\n", pstr);
            printf("  в одном столбце:          %d\n", pstolb);
            printf("  в строке и в столбце:     %d\n", pstr + pstolb);

            maxv = maxkoord(b, N2, &rmax, &cmax);
            printf("Максимум: %d, координаты (%d, %d)\n", maxv, rmax, cmax);
            break;

        case 3:
            zap_football(match, ROWS3, COLS3);

            printf("\nРезультаты матчей (забито / пропущено):\n");
            for (j = 0; j < COLS3; j++)
            {
                printf("Матч %2d: %2d - %2d\n", j + 1, match[0][j], match[1][j]);
            }

            printf("\nОбщее количество очков: %d\n", calculate_points(match, COLS3));
            break;

        case 0:
            printf("Завершение работы.\n");
            break;

        default:
            printf("Ошибка: неверный пункт меню.\n");
            break;
        }
    } while (choice != 0);
    return 0;
}

int zap1(int a[MAX1][MAX1], int rows, int cols)
{
    int i, j;
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            a[i][j] = i + j;
        }
    }
    return 0;
}

double minstroka(int a[MAX1][MAX1], int cols, int r)
{
    int j;
    double m = a[r][0];
    for (j = 1; j < cols; j++)
    {
        if (a[r][j] < m) m = a[r][j];
    }
    return m;
}

double maxstolbec(int a[MAX1][MAX1], int rows, int c)
{
    int i;
    double m = a[0][c];
    for (i = 1; i < rows; i++)
    {
        if (a[i][c] > m) m = a[i][c];
    }
    return m;
}

int poiskdiag(int a[MAX1][MAX1], int rows, int cols, int val)
{
    int i, lim = (rows < cols) ? rows : cols;
    for (i = 0; i < lim; i++)
    {
        if (a[i][i] == val) return i;
    }
    return -1;
}

int zap2(int b[N2][N2], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            b[i][j] = rand() % 21 - 10;
        }
    }
    return 0;
}

int transp(int src[N2][N2], int dst[N2][N2], int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
        {
            dst[j][i] = src[i][j];
        }
    }
    return 0;
}

int knenul(int b[N2][N2], int n)
{
    int j, cnt = 0;
    for (j = 0; j < n; j++)
    {
        if (b[0][j] != 0) cnt++;
    }
    return cnt;
}

int parystr(int b[N2][N2], int n)
{
    int i, j, cnt = 0;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n - 1; j++)
        {
            if (b[i][j] == b[i][j + 1]) cnt++;
        }
    }
    return cnt;
}

int parystolb(int b[N2][N2], int n)
{
    int i, j, cnt = 0;
    for (j = 0; j < n; j++)
    {
        for (i = 0; i < n - 1; i++)
        {
            if (b[i][j] == b[i + 1][j]) cnt++;
        }
    }
    return cnt;
}

int maxkoord(int b[N2][N2], int n, int* rmax, int* cmax)
{
    int i, j, m = b[0][0];
    *rmax = 0;
    *cmax = 0;
    for (j = 0; j < n; j++)
    {
        for (i = 0; i < n; i++)
        {
            if (b[i][j] > m || (b[i][j] == m && j == *cmax))
            {
                m = b[i][j];
                *rmax = i;
                *cmax = j;
            }
        }
    }
    return m;
}

int zap_football(int match[ROWS3][COLS3], int r, int c)
{
    int i, j;
    for (i = 0; i < r; i++)
    {
        for (j = 0; j < c; j++)
        {
            match[i][j] = rand() % 6;
        }
    }
    return 0;
}

int calculate_points(int match[ROWS3][COLS3], int c)
{
    int j, points = 0;
    int scored, conceded;

    for (j = 0; j < c; j++)
    {
        scored = match[0][j];
        conceded = match[1][j];

        if (scored > conceded) points += 3;
        else if (scored == conceded) points += 1;
       
    }
    return points;
}