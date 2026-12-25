// Учебная практика. Вариант 11.
// Матрица A = A^T размера N x N, формат хранения COO,
// N = 10, rho = 0.4. Тип данных: float.
// Задание: вычислить норму ||A||_2.
// Используются Алгоритмы 1, 2, 4, 5 из методических указаний.

#include <clocale>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <vector>

using namespace std;

const int N = 10;        // размерность матрицы
const float RHO = 0.4f;  // заданная плотность

// Формат COO: значения ненулевых элементов, номера строк и столбцов
struct COO {
    vector<float> val;
    vector<int> row;
    vector<int> col;
};

// Алгоритм 1: создание матрицы A заданной плотности
// rho = Nnz / N^2. Ветка для A = A^T: вместе с a[i][k]
// заполняется симметричный элемент a[k][i].
void algorithm1(float a[N][N], int &nStar) {
    nStar = static_cast<int>(RHO * N / 2.0f);
    for (int i = 0; i < N; ++i) {
        a[i][i] = static_cast<float>(N * i + i + 1) / (N * N);
        for (int j = 1; j <= nStar; ++j) {
            int shift = static_cast<int>(N * j * j / nStar / nStar);
            int k = (i + shift) % N;
            if (a[i][k] == 0.0f) {
                a[i][k] =
                    static_cast<float>(N * i + k + 1) / (N * N);
                a[k][i] = a[i][k];
            }
        }
    }
}

// Алгоритм 2: создание симметричной матрицы A = A^T
void algorithm2(float a[N][N]) {
    for (int i = 0; i < N; ++i)
        for (int j = i; j < N; ++j)
            a[j][i] = a[i][j];
}

// Алгоритм 4: нормирование A = [a_ij : 0 <= a_ij <= 100]
void algorithm4(float a[N][N]) {
    // По построению a[N-1][N-1] = max a_ij
    for (int i = 0; i < N; ++i)
        for (int j = i; j < N; ++j) {
            a[i][j] = a[i][j] * 100.0f / a[N - 1][N - 1];
            a[j][i] = a[i][j];
        }
}

// Алгоритм 5: вычисление нормы ||A||_2
float algorithm5(const float a[N][N]) {
    float mu = 0.0f;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            mu += a[i][j] * a[i][j];
    return sqrt(mu);
}

// Перевод матрицы в формат COO (обход по строкам)
COO toCOO(const float a[N][N]) {
    COO coo;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (a[i][j] != 0.0f) {
                coo.val.push_back(a[i][j]);
                coo.row.push_back(i);
                coo.col.push_back(j);
            }
    return coo;
}

// Номер диапазона значений (п. 4.3), 0 для нулевого элемента
int rangeNumber(float v) {
    if (v == 0.0f) return 0;
    if (v < 1.0f) return 1;
    if (v < 10.0f) return 2;
    if (v < 20.0f) return 3;
    if (v < 30.0f) return 4;
    if (v < 40.0f) return 5;
    if (v < 50.0f) return 6;
    if (v < 60.0f) return 7;
    if (v < 70.0f) return 8;
    return 9;
}

// Текстовое описание диапазона для таблицы
const char *rangeTitle(int r) {
    static const char *titles[] = {
        "", "0 < a < 1", "1 <= a < 10", "10 <= a < 20",
        "20 <= a < 30", "30 <= a < 40", "40 <= a < 50",
        "50 <= a < 60", "60 <= a < 70", "70 <= a <= 100"};
    return titles[r];
}

void printMatrix(const float a[N][N], const char *title) {
    cout << title << "\n";
    cout << "      ";
    for (int j = 0; j < N; ++j) cout << setw(7) << j;
    cout << "\n";
    for (int i = 0; i < N; ++i) {
        cout << setw(4) << i << "  ";
        for (int j = 0; j < N; ++j)
            cout << setw(7) << fixed << setprecision(2) << a[i][j];
        cout << "\n";
    }
}

int main() {
    setlocale(LC_ALL, "");
    float a[N][N] = {};
    int nStar = 0;

    algorithm1(a, nStar);
    algorithm2(a);

    cout << "Вариант 11: A = A^T, формат COO, N = " << N
         << ", rho = " << fixed << setprecision(1) << RHO
         << ", тип float\n";
    cout << "N* = [rho * N / 2] = " << nStar << "\n\n";
    printMatrix(a, "Матрица A после Алгоритмов 1 и 2 "
                   "(до нормирования):");

    algorithm4(a);
    cout << "\n";
    printMatrix(a, "Матрица A после Алгоритма 4 "
                   "(нормирование):");

    COO coo = toCOO(a);
    cout << "\nФормат COO, Nnz = " << coo.val.size()
         << ", фактическая плотность = " << fixed << setprecision(2)
         << static_cast<float>(coo.val.size()) / (N * N) << "\n";
    cout << "Aij (значения): [";
    for (size_t p = 0; p < coo.val.size(); ++p)
        cout << (p ? ", " : "") << fixed << setprecision(1)
             << coo.val[p];
    cout << "]\nI (номера строк): [";
    for (size_t p = 0; p < coo.row.size(); ++p)
        cout << (p ? ", " : "") << coo.row[p];
    cout << "]\nJ (номера столбцов): [";
    for (size_t p = 0; p < coo.col.size(); ++p)
        cout << (p ? ", " : "") << coo.col[p];
    cout << "]\n\n";

    cout << "Портрет положения ненулевых элементов "
            "(* — ненулевой, . — нулевой):\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j)
            cout << (a[i][j] != 0.0f ? "* " : ". ");
        cout << "\n";
    }

    cout << "\nПортрет диапазонов значений:\n";
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            int r = rangeNumber(a[i][j]);
            if (r == 0) cout << ". ";
            else cout << r << " ";
        }
        cout << "\n";
    }

    cout << "\nРаспределение ненулевых элементов "
            "по диапазонам:\n";
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            if (a[i][j] != 0.0f) {
                int r = rangeNumber(a[i][j]);
                cout << "a[" << i << "][" << j << "] = "
                     << setw(6) << fixed << setprecision(2) << a[i][j]
                     << "  диапазон " << r
                     << " (" << rangeTitle(r) << ")\n";
            }

    float norm = algorithm5(a);
    cout << "\n||A||_2 = " << fixed << setprecision(4) << norm
         << "\n";
    return 0;
}
