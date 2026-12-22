#include <cmath>
#include <cstdarg>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;

// 1. Параметры по умолчанию и структура.
struct Student {
    string surname;
    int course;
    string group;
};

void printStudent(string name = "Кулянов", int course = 1,
                  string group = "ИКС-26-1б") {
    Student s{name, course, group};
    cout << s.surname << ", курс " << s.course
         << ", группа " << s.group << '\n';
}

// 2. После n передаются ровно n чисел типа double.
double mean(int n, ...) {
    if (n <= 0) throw invalid_argument("Список пуст");
    va_list args;
    va_start(args, n);
    double sum = 0;
    for (int i = 0; i < n; ++i)
        sum += va_arg(args, double);
    va_end(args);
    return sum / n;
}

// 3. Перегрузки. Возвращаем номер с единицы.
// Для пустого массива номер равен нулю.
int maxPos(const char a[], int n) {
    if (n <= 0) return 0;
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[best]) best = i;
    return best + 1;
}

int maxPos(const int a[], int n) {
    if (n <= 0) return 0;
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[best]) best = i;
    return best + 1;
}

int maxPos(const double a[], int n) {
    if (n <= 0) return 0;
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[best]) best = i;
    return best + 1;
}

// 4. Один алгоритм для всех трёх типов.
template<class T>
int maxPosT(const T a[], int n) {
    if (n <= 0) return 0;
    int best = 0;
    for (int i = 1; i < n; ++i)
        if (a[i] > a[best]) best = i;
    return best + 1;
}

// 5. Уравнение и его производная на [2, 4].
double f(double x) {
    return 3 * x - 4 * log(x) - 5;
}

double df(double x) {
    return 3 - 4 / x;
}

using Function = double (*)(double);

double newton(Function F, Function dF,
              double x, double eps) {
    cout << fixed << setprecision(9);
    cout << " n       x_n         F(x_n)        F'(x_n)"
         << "      x_(n+1)       |шаг|\n";
    for (int n = 0; n < 100; ++n) {
        double y = F(x);
        double slope = dF(x);
        if (abs(slope) < 1e-12)
            throw runtime_error("Малая производная");
        double next = x - y / slope;
        double step = abs(next - x);
        cout << setw(2) << n << setw(14) << x
             << setw(14) << y << setw(14) << slope
             << setw(14) << next << setw(14) << step << '\n';
        if (step <= eps) return next;
        x = next;
    }
    throw runtime_error("Исчерпан лимит шагов");
}

int main() {
    try {
        cout << "1. Параметры по умолчанию\n";
        printStudent();
        printStudent("Иванов");
        printStudent("Петров", 2, "ИКС-25-1б");

        cout << "\n2. Среднее арифметическое\n";
        cout << "4, 6 -> " << mean(2, 4.0, 6.0) << '\n';
        cout << "1, 2, 3, 4 -> "
             << mean(4, 1.0, 2.0, 3.0, 4.0) << '\n';

        char c[] = {'A', 'Z', 'B'};
        int i[] = {7, 2, 9, 9};
        double d[] = {-1.5, -4.0, -2.0};

        cout << "\n3. Номер максимума, перегрузки\n";
        cout << "char   " << maxPos(c, 3) << '\n';
        cout << "int    " << maxPos(i, 4) << '\n';
        cout << "double " << maxPos(d, 3) << '\n';

        cout << "\n4. Номер максимума, шаблон\n";
        cout << "char   " << maxPosT<char>(c, 3) << '\n';
        cout << "int    " << maxPosT<int>(i, 4) << '\n';
        cout << "double " << maxPosT<double>(d, 3) << '\n';

        cout << "\n5. Метод Ньютона на [2, 4]\n";
        const double eps = 0.001;
        const double reference = 3.2300;
        // f(4) > 0 и f''(4) > 0, поэтому x0 = 4.
        double root = newton(f, df, 4.0, eps);
        cout << "Корень = " << root << '\n';
        cout << "F(x) = " << f(root) << '\n';
        cout << "Разность с 3.2300 по модулю = "
             << abs(root - reference) << '\n';
        cout << setprecision(4) << "Ответ = " << root << '\n';
    } catch (const exception& e) {
        cerr << e.what() << '\n';
        return 1;
    }
    return 0;
}
