#include <iostream>
#include <cctype>
#include <iomanip>
#include <vector>
#include <utility>

// Для модуля минимального 32-битного int нужен более широкий тип.
using Matrix = std::vector<std::vector<long long>>;
using Point = std::pair<int, int>;

// Только левый верхний элемент задан заранее.
Matrix snake(int n, int m) {
    if (n <= 0 || m <= 0) return {};
    Matrix a(n, std::vector<long long>(m));
    a[0][0] = 10;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            if (i == 0 && j == 0) continue;
            // В каждой второй строке вводим справа налево.
            int col = (i % 2 == 0) ? j : m - 1 - j;
            int value;
            if (!(std::cin >> value)) return {};
            // После числа допустим пробельный символ или конец ввода.
            int next = std::cin.peek();
            if (next != std::char_traits<char>::eof() && !std::isspace(next))
                return {};
            a[i][col] = value;
        }
    }
    return a;
}

// При повороте по часовой стрелке первый столбец читаем снизу вверх.
Matrix rotate90(const Matrix& matrix) {
    if (matrix.empty() || matrix[0].empty()) return {};
    const int n = static_cast<int>(matrix.size());       // строк в исходной
    const int m = static_cast<int>(matrix[0].size());    // столбцов в исходной
    // Новая матрица: m строк × n столбцов
    Matrix rotated(m, std::vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            rotated[j][n - 1 - i] = matrix[i][j];
    return rotated;
}

// В списке координат строки и столбцы нумеруются с нуля.
std::vector<Point> findSaddlePoints(const Matrix& a) {
    std::vector<Point> result;
    if (a.empty() || a[0].empty()) return result;
    const int n = static_cast<int>(a.size());
    const int m = static_cast<int>(a[0].size());
    for (int i = 0; i < n; ++i) {
        // 1. Находим минимум в строке i
        long long rowMin = a[i][0];
        for (int j = 1; j < m; ++j)
            if (a[i][j] < rowMin) rowMin = a[i][j];

        // 2. Для каждого элемента строки, равного rowMin,
        //    проверяем, что он максимален в своём столбце j
        for (int j = 0; j < m; ++j) {
            if (a[i][j] != rowMin) continue;

            bool isColMax = true;
            for (int k = 0; k < n; ++k) {
                if (a[k][j] > a[i][j]) {
                    isColMax = false;
                    break;
                }
            }
            if (isColMax)
                result.emplace_back(i, j);
        }
    }

    return result;
}

// Заменяет каждый отрицательный элемент его модулем.
// Нули и положительные числа остаются без изменений.
void absMatr(Matrix& a) {
    for (auto& row : a)
        for (long long& x : row)
            if (x < 0)
                x = -x;
}

#ifndef VARIANT12_TEST
static void printMatrix(const Matrix& a, const char* title) {
    std::cout << title << "\n";
    if (a.empty() || a[0].empty()) {
        std::cout << "Матрица пуста\n\n";
        return;
    }
    for (const auto& row : a) {
        for (long long x : row)
            std::cout << " " << std::setw(4) << x;
        std::cout << "\n";
    }
    std::cout << "\n";
}

int main() {
    const int n = 6, m = 5;

    // 1. Заполнение матрицы 6×5 «змейкой»
    std::cout << "Первый элемент равен 10. Введите " << n * m - 1
              << " целых чисел в порядке обхода змейкой.\n";
    Matrix a = snake(n, m);
    if (a.empty()) {
        std::cerr << "Ошибка ввода. Ожидалось 29 целых чисел.\n";
        return 1;
    }
    printMatrix(a, "1. Исходная матрица 6×5:");

    // 2. Поворот на 90° по часовой стрелке (6×5 -> 5×6)
    Matrix r = rotate90(a);
    printMatrix(r, "2. Матрица после поворота на 90°:");

    // 3. Поиск седловых точек (на повёрнутой матрице 5×6)
    auto pts = findSaddlePoints(r);
    std::cout << "3. Седловые точки (строка, столбец — с 1):\n";
    if (pts.empty()) {
        std::cout << "   нет\n";
    } else {
        // При выводе нумеруем строки и столбцы с единицы.
        for (const auto& [row, col] : pts)
            std::cout << "   (" << row + 1 << ", " << col + 1 << ")\n";
    }
    std::cout << "\n";

    // Поиск не меняет матрицу, но её нужно вывести после операции.
    printMatrix(r, "После поиска седловых точек:");

    // 4. Замена отрицательных чисел их модулями
    absMatr(r);
    printMatrix(r, "4. Матрица после замены отрицательных чисел:");

    return 0;
}
#endif
