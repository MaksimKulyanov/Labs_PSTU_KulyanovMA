#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include <cstring>
using namespace std;

struct Node { char* key; Node* prev; Node* next; };
struct List { Node* first = nullptr; Node* last = nullptr; int size = 0; };

bool insertAt(List& list, int position, const string& value) {
    if (position < 1 || position > list.size + 1) return false;
    Node* next = list.first;
    for (int i = 1; i < position; ++i) next = next->next;
    Node* prev = next ? next->prev : list.last;
    char* key = new char[value.size() + 1];
    memcpy(key, value.c_str(), value.size() + 1);
    Node* node = new Node{key, prev, next};
    if (prev) prev->next = node; else list.first = node;
    if (next) next->prev = node; else list.last = node;
    ++list.size;
    return true;
}
bool eraseAt(List& list, int position) {
    if (position < 1 || position > list.size) return false;
    Node* node = list.first;
    for (int i = 1; i < position; ++i) node = node->next;
    if (node->prev) node->prev->next = node->next; else list.first = node->next;
    if (node->next) node->next->prev = node->prev; else list.last = node->prev;
    delete[] node->key;
    delete node; --list.size;
    return true;
}
void print(const List& list) {
    if (!list.first) { cout << "Список пустой\n"; return; }
    int i = 1;
    for (Node* p = list.first; p; p = p->next) cout << i++ << ". " << p->key << '\n';
}
void destroy(List& list) { while (list.size) eraseAt(list, 1); }
bool save(const List& list, const string& path) {
    ofstream out(path);
    if (!out) return false;
    for (Node* p = list.first; p; p = p->next) out << p->key << '\n';
    out.close(); return bool(out);
}
bool load(List& list, const string& path) {
    ifstream in(path);
    if (!in) return false;
    string value;
    while (getline(in, value)) insertAt(list, list.size + 1, value);
    return !in.bad();
}
int main() {
    List list; int n;
    cout << "Количество элементов: ";
    if (!(cin >> n) || n < 0 || n > 1000) { cerr << "Некорректное количество\n"; return 1; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < n; ++i) {
        string value; cout << "Строка " << i + 1 << ": ";
        if (!getline(cin, value)) { destroy(list); return 1; }
        insertAt(list, list.size + 1, value);
    }
    cout << "Исходный список:\n"; print(list);
    int k;
    cout << "Сколько элементов удалить: ";
    if (!(cin >> k) || k < 0 || k > list.size) { cerr << "Некорректное количество\n"; destroy(list); return 1; }
    for (int i = 0; i < k; ++i) {
        int position; cout << "Номер для удаления: ";
        if (!(cin >> position) || !eraseAt(list, position)) { cerr << "Неверный номер\n"; destroy(list); return 1; }
        print(list);
    }
    cout << "Добавление " << k << " элементов:\n";
    for (int i = 0; i < k; ++i) {
        int position; string value;
        cout << "Номер для вставки: ";
        if (!(cin >> position) || position < 1 || position > list.size + 1) { cerr << "Неверный номер\n"; destroy(list); return 1; }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Строка: ";
        if (!getline(cin, value)) { destroy(list); return 1; }
        insertAt(list, position, value); print(list);
    }
    if (!save(list, "list.txt")) { cerr << "Ошибка записи файла\n"; destroy(list); return 1; }
    destroy(list); cout << "После уничтожения:\n"; print(list);
    if (!load(list, "list.txt")) { cerr << "Ошибка чтения файла\n"; destroy(list); return 1; }
    cout << "Восстановленный список:\n"; print(list);
    destroy(list);
}
