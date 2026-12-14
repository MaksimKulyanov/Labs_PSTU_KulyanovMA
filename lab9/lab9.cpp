#include <iostream>
#include <fstream>
#include <string>
#include <codecvt>
#include <locale>
using namespace std;

wstring wide(const string& s) {
    wstring_convert<codecvt_utf8<wchar_t>> converter;
    return converter.from_bytes(s);
}
bool containsA(const wstring& s) {
    return s.find(L'А') != wstring::npos || s.find(L'а') != wstring::npos;
}
int vowels(const wstring& s) {
    const wstring letters = L"аеёиоуыэюяАЕЁИОУЫЭЮЯ";
    int count = 0;
    for (wchar_t c : s) if (letters.find(c) != wstring::npos) ++count;
    return count;
}
bool createFile(const string& name) {
    ofstream out(name);
    if (!out) return false;
    cout << "Введите 10 строк:\n";
    for (int i = 0; i < 10; ++i) {
        string line;
        if (!getline(cin, line)) return false;
        out << line << '\n';
    }
    out.close();
    return bool(out);
}
bool printFile(const string& name) {
    ifstream in(name);
    if (!in) return false;
    string line;
    while (getline(in, line)) cout << line << '\n';
    return !in.bad();
}
bool process(const string& src, const string& dst, int n1, int n2, int& bestLine, int& bestCount) {
    ifstream in(src); ofstream out(dst);
    if (!in || !out) return false;
    string line; int sourceLine = 0, resultLine = 0;
    bestLine = 0; bestCount = -1;
    while (getline(in, line)) {
        ++sourceLine;
        if (sourceLine < n1 || sourceLine > n2) continue;
        wstring text = wide(line);
        if (containsA(text)) continue;
        out << line << '\n'; ++resultLine;
        int count = vowels(text);
        if (count > bestCount) { bestCount = count; bestLine = resultLine; }
    }
    if (in.bad()) return false;
    out.close(); return bool(out);
}
int main() {
    if (!createFile("F1.txt")) { cerr << "Ошибка записи F1\n"; return 1; }
    int n1, n2;
    cout << "Введите N1 и N2 включительно: ";
    if (!(cin >> n1 >> n2) || n1 < 1 || n2 < n1 || n2 > 10) { cerr << "Некорректный диапазон\n"; return 1; }
    cout << "F1:\n";
    if (!printFile("F1.txt")) { cerr << "Ошибка чтения F1\n"; return 1; }
    int bestLine, bestCount;
    try {
        if (!process("F1.txt", "F2.txt", n1, n2, bestLine, bestCount)) { cerr << "Ошибка файлов\n"; return 1; }
    } catch (const range_error&) { cerr << "Текст должен быть в UTF-8\n"; return 1; }
    cout << "F2:\n";
    if (!printFile("F2.txt")) { cerr << "Ошибка чтения F2\n"; return 1; }
    if (bestLine) cout << "Номер строки F2: " << bestLine << ", гласных: " << bestCount << '\n';
    else cout << "F2 пуст\n";
}
