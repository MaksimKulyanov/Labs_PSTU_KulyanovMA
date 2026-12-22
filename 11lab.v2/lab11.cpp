#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <cstring>
#include <stdexcept>
#include <utility>
#include <type_traits>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

// У каждого узла своя копия строки, как в первой версии работы.
struct Key {
    char* key;
    explicit Key(const string& s) {
        key = new char[s.size() + 1];
        memcpy(key, s.c_str(), s.size() + 1);
    }
    ~Key() { delete[] key; }
    Key(const Key&) = delete;
    Key& operator=(const Key&) = delete;
};

struct Single : Key {
    Single* next = nullptr;
    using Key::Key;
};

struct Double : Key {
    Double* next = nullptr;
    Double* prev = nullptr;
    using Key::Key;
};

// У однонаправленного узла поля prev нет.
void setPrev(Single*, Single*) {}
void setPrev(Double* node, Double* prev) {
    if (node) node->prev = prev;
}

template<class Node>
class List {
    Node* first = nullptr;
    Node* last = nullptr;
    int count = 0;

    // Вставка готового узла после left. nullptr означает начало.
    void link(Node* left, Node* item) {
        Node* right = left ? left->next : first;
        item->next = right;
        setPrev(item, left);
        setPrev(right, item);
        if (left) left->next = item;
        else first = item;
        if (!right) last = item;
        ++count;
    }

    Node* before(int pos) const {
        if (pos == 1) return nullptr;
        if (pos == count + 1) return last;
        Node* p = first;
        for (int i = 2; i < pos; ++i) p = p->next;
        return p;
    }

public:
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;
    ~List() { clear(); }
    int size() const { return count; }

    bool insertAt(int pos, const string& value) {
        if (pos < 1 || pos > count + 1) return false;
        link(before(pos), new Node(value));
        return true;
    }

    bool eraseAt(int pos) {
        if (pos < 1 || pos > count) return false;
        Node* left = before(pos);
        Node* item = left ? left->next : first;
        if (left) left->next = item->next;
        else first = item->next;
        if (item == last) last = left;
        setPrev(item->next, left);
        delete item;
        --count;
        return true;
    }

    void clear() {
        while (first) eraseAt(1);
    }

    int find(const string& value) const {
        int i = 1;
        for (Node* p = first; p; p = p->next, ++i)
            if (value == p->key) return i;
        return 0;
    }

    bool insertNear(const string& key, const string& s, bool after) {
        int pos = find(key);
        return pos != 0 && insertAt(pos + (after ? 1 : 0), s);
    }

    bool eraseMany(int pos, int k) {
        if (pos < 1 || pos > count + 1 || k < 0 ||
            k > count - pos + 1) return false;
        // На место удалённого узла каждый раз приходит следующий.
        for (int i = 0; i < k; ++i) eraseAt(pos);
        return true;
    }

    void print(const string& label) const {
        cout << label << "  ";
        if (!first) cout << "Список пустой";
        for (Node* p = first; p; p = p->next) {
            cout << "[" << p->key << "]";
            if (p->next) cout << " ";
        }
        cout << '\n';
    }

    void printBack() const {
        if constexpr (is_same_v<Node, Double>) {
            cout << "Обратный обход ";
            for (Node* p = last; p; p = p->prev)
                cout << " [" << p->key << "]";
            if (!last) cout << " (пусто)";
            cout << '\n';
        }
    }

    void insertionSort() {
        Node* rest = first;
        first = last = nullptr;
        count = 0;
        cout << "Сортировка вставками по возрастанию\n";
        // В first..last накоплена отсортированная часть.
        while (rest) {
            Node* item = rest;
            rest = rest->next;
            setPrev(rest, nullptr);
            Node* left = nullptr;
            Node* p = first;
            while (p && strcmp(p->key, item->key) <= 0) {
                left = p;
                p = p->next;
            }
            link(left, item);
            cout << "  Шаг " << count << "  +" << item->key << "  ";
            print("Готово");
            cout << "         Осталось  ";
            for (p = rest; p; p = p->next)
                cout << "[" << p->key << "] ";
            cout << (rest ? "" : "(пусто)") << '\n';
        }
        print("Итог");
    }

    void save(const string& path) const {
        ofstream out(path);
        for (Node* p = first; p; p = p->next)
            out << p->key << '\n';
        out.close();
        if (!out) throw runtime_error("Ошибка записи " + path);
    }

    void load(const string& path) {
        ifstream in(path);
        if (!in) throw runtime_error("Ошибка открытия " + path);
        List<Node> temp;
        string s;
        while (getline(in, s)) temp.insertAt(temp.size() + 1, s);
        if (in.bad()) throw runtime_error("Ошибка чтения " + path);
        swap(first, temp.first);
        swap(last, temp.last);
        swap(count, temp.count);
    }
};

// Позиционные операции выполняются над списком, на котором
// построена структура. Обычный доступ к стеку и очереди ограничен.
template<class Node>
struct Stack {
    List<Node> data;
    void push(const string& s) { data.insertAt(1, s); }
    bool pop() { return data.eraseAt(1); }
};

template<class Node>
struct Queue {
    List<Node> data;
    void enqueue(const string& s) {
        data.insertAt(data.size() + 1, s);
    }
    bool dequeue() { return data.eraseAt(1); }
};

string line(const string& prompt) {
    cout << prompt;
    string s;
    if (!getline(cin, s)) throw runtime_error("Ввод завершён");
    return s;
}

int number(const string& prompt, int low, int high) {
    while (true) {
        istringstream in(line(prompt));
        int x;
        char extra;
        if (in >> x && !(in >> extra) && low <= x && x <= high)
            return x;
        cout << "Введите целое число от " << low << " до "
             << high << ".\n";
    }
}

template<class Node>
void restore(List<Node>& a, const string& path) {
    a.save(path);
    cout << "Сохранено в " << path << '\n';
    a.clear();
    a.print("После очистки");
    a.load(path);
    a.print("Из файла");
}

// Вариант 14. Номера выбираются заново на каждом шаге.
template<class Node>
void variant(List<Node>& a, const string& path, bool demo) {
    int k = demo ? 2 : number("Сколько удалить и вставить (K)? ",
                              0, a.size());
    for (int i = 0; i < k; ++i) {
        int pos = demo ? (i == 0 ? 2 : 3)
                       : number("Номер для удаления: ", 1, a.size());
        a.eraseAt(pos);
        a.print("Удаление №" + to_string(pos));
    }
    for (int i = 0; i < k; ++i) {
        int pos = demo ? (i == 0 ? 1 : 3)
                       : number("Номер вставки: ", 1, a.size() + 1);
        string s = demo ? (i == 0 ? "K" : "F") : line("Строка: ");
        a.insertAt(pos, s);
        a.print("Вставка №" + to_string(pos));
    }
    restore(a, path);
}

template<class Node>
void example(List<Node>& a, const string& path) {
    a.print("Исходные данные");
    a.insertAt(1, "C");
    a.print("В начало");
    a.insertAt(a.size() + 1, "A");
    a.print("В конец");
    a.insertAt(2, "E");
    a.print("На место 2");
    a.insertNear("E", "B", false);
    a.print("Перед E");
    a.insertNear("E", "G", true);
    a.print("После E");
    a.eraseMany(2, 2);
    a.print("Удалить 2 с места 2");
    a.insertAt(2, "H");
    a.insertAt(3, "B");
    a.print("Вставить H, B с места 2");
    cout << "Вариант 14. Два удаления и две вставки\n";
    variant(a, path, true);
    a.insertionSort();
    a.printBack();
    a.clear();
    a.print("После удаления");
}

template<class Node>
void demoAll(const string& type, const string& suffix) {
    List<Node> list;
    cout << "\nСтруктура: " << type << "\n";
    list.insertAt(1, "D");
    list.insertAt(2, "M");
    example(list, "demo_list" + suffix);

    Stack<Node> st;
    cout << "\nСтек (" << type << "), вершина слева\n";
    for (string s : {"M", "D", "X"}) st.push(s);
    st.data.print("push M, D, X");
    st.pop();
    st.data.print("pop");
    example(st.data, "demo_stack" + suffix);

    Queue<Node> q;
    cout << "\nОчередь (" << type << "), выход слева\n";
    for (string s : {"X", "D", "M"}) q.enqueue(s);
    q.data.print("enqueue X, D, M");
    q.dequeue();
    q.data.print("dequeue");
    example(q.data, "demo_queue" + suffix);
}

template<class Node>
void edit(int kind, const string& suffix) {
    List<Node> list;
    Stack<Node> st;
    Queue<Node> q;
    List<Node>& a = kind == 1 ? list : (kind == 2 ? st.data : q.data);
    string names[] = {"", "list", "stack", "queue"};
    string path = names[kind] + suffix;
    if (kind == 2) cout << "Вершина слева. Последняя строка сверху.\n";
    if (kind == 3) cout << "Начало очереди слева.\n";
    int n = number("Количество строк: ", 0, 1000);
    for (int i = 0; i < n; ++i) {
        string s = line("Строка " + to_string(i + 1) + ": ");
        if (kind == 1) a.insertAt(a.size() + 1, s);
        if (kind == 2) st.push(s);
        if (kind == 3) q.enqueue(s);
    }

    while (true) {
        a.print("\nСейчас");
        a.printBack();
        cout << "1 В начало   2 В конец   3 По номеру\n"
             << "4 Перед строкой   5 После строки   6 Удалить k\n"
             << "7 Вставить k   8 Сортировка   9 Очистить\n"
             << "10 Вариант 14. Удалить и вставить K, файл\n"
             << "11 Сохранить   12 Загрузить   0 Назад\n";
        if (kind == 2) cout << "13 push   14 pop\n";
        if (kind == 3) cout << "13 enqueue   14 dequeue\n";
        int op = number("Действие: ", 0, kind == 1 ? 12 : 14);
        if (op == 0) return;
        try {
            if (op >= 1 && op <= 3) {
                int pos = op == 1 ? 1 : a.size() + 1;
                if (op == 3) pos = number("Номер: ", 1, a.size() + 1);
                a.insertAt(pos, line("Строка: "));
            } else if (op == 4 || op == 5) {
                string key = line("Искомая строка: ");
                if (!a.find(key)) cout << "Строка не найдена.\n";
                else a.insertNear(key, line("Новая строка: "), op == 5);
            } else if (op == 6) {
                if (!a.size()) {
                    cout << "Удалять нечего.\n";
                    continue;
                }
                int pos = number("С номера: ", 1, a.size());
                int k = number("Сколько: ", 0, a.size() - pos + 1);
                a.eraseMany(pos, k);
            } else if (op == 7) {
                int pos = number("С номера: ", 1, a.size() + 1);
                int k = number("Сколько: ", 0, 1000);
                for (int i = 0; i < k; ++i)
                    a.insertAt(pos + i, line("Строка: "));
            } else if (op == 8) a.insertionSort();
            else if (op == 9) a.clear();
            else if (op == 10) variant(a, path, false);
            else if (op == 11) {
                a.save(path);
                cout << "Сохранено в " << path << '\n';
            } else if (op == 12) a.load(path);
            else if (op == 13) {
                string s = line("Строка: ");
                if (kind == 2) st.push(s);
                else q.enqueue(s);
            } else if (op == 14) {
                bool ok = kind == 2 ? st.pop() : q.dequeue();
                if (!ok) cout << "Структура пуста.\n";
            }
        } catch (const runtime_error& e) {
            if (!cin) throw;
            cout << e.what() << '\n';
        }
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        cout << "Лабораторная 11. Вариант 14. Нумерация с 1.\n";
        while (true) {
            cout << "\n1 Демонстрация всех структур   2 Ручной ввод"
                 << "   0 Выход\n";
            int mode = number("Режим: ", 0, 2);
            if (mode == 0) return 0;
            if (mode == 1) {
                demoAll<Single>("однонаправленный список", "_1.txt");
                demoAll<Double>("двунаправленный список", "_2.txt");
            } else {
                int kind = number("1 Список  2 Стек  3 Очередь: ", 1, 3);
                int type = number("1 Однонаправленный список, "
                                  "2 Двунаправленный: ", 1, 2);
                if (type == 1) edit<Single>(kind, "_1.txt");
                else edit<Double>(kind, "_2.txt");
            }
        }
    } catch (const runtime_error& e) {
        cerr << e.what() << '\n';
        return 1;
    }
}
