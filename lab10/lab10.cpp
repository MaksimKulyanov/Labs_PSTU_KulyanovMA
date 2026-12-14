#include <iostream>
#include <limits>
using namespace std;

int** create(int rows, int cols) {
    int** a = new int*[rows];
    for (int i = 0; i < rows; ++i) a[i] = new int[cols];
    return a;
}
void destroy(int** a, int rows) {
    for (int i = 0; i < rows; ++i) delete[] a[i];
    delete[] a;
}
void print(int** a, int rows, int cols) {
    if (rows == 0 || cols == 0) { cout << "Пустая матрица\n"; return; }
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) cout << a[i][j] << ' ';
        cout << '\n';
    }
}
int** transform(int** a, int rows, int cols, int& minRow, int& minCol) {
    minRow = minCol = 0;
    for (int i = 0; i < rows; ++i)
        for (int j = 0; j < cols; ++j)
            if (a[i][j] < a[minRow][minCol]) { minRow = i; minCol = j; }
    int** result = create(rows - 1, cols - 1);
    int r = 0;
    for (int i = 0; i < rows; ++i) if (i != minRow) {
        int c = 0;
        for (int j = 0; j < cols; ++j) if (j != minCol) result[r][c++] = a[i][j];
        ++r;
    }
    return result;
}
int main() {
    int rows, cols;
    cout << "Количество строк и столбцов: ";
    if (!(cin >> rows >> cols) || rows < 1 || cols < 1 || rows > 100 || cols > 100) {
        cerr << "Размеры должны быть от 1 до 100\n"; return 1;
    }
    int** a = create(rows, cols);
    cout << "Введите элементы:\n";
    for (int i = 0; i < rows; ++i) for (int j = 0; j < cols; ++j)
        if (!(cin >> a[i][j])) { cerr << "Ошибка ввода\n"; destroy(a, rows); return 1; }
    cout << "Исходная матрица:\n"; print(a, rows, cols);
    int minRow, minCol;
    int** result = transform(a, rows, cols, minRow, minCol);
    cout << "Первый минимум: строка " << minRow + 1 << ", столбец " << minCol + 1 << '\n';
    cout << "Результат:\n"; print(result, rows - 1, cols - 1);
    destroy(a, rows); destroy(result, rows - 1);
}
