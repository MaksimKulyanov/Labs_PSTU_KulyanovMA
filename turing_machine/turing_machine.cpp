#include <iostream>
#include <map>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

struct Pravilo {
    string sostoyanie;
    char simvol;
    char zapis;
    int sdvig; // -1 — влево, 0 — остановка, 1 — вправо
    string sleduyushchee;
};

struct Rezultat {
    bool prinyato;
    string lenta;
    int shagi;
    string sostoyanie;
};

class MashinaTyuringa {
    map<int, char> yacheyki;
    vector<Pravilo> pravila;
    string sostoyanie = "q0";
    int golovka = 0;

    char prochitat() const {
        auto it = yacheyki.find(golovka);
        return it == yacheyki.end() ? '_' : it->second;
    }

    void zapisat(char simvol) {
        if (simvol == '_') yacheyki.erase(golovka);
        else yacheyki[golovka] = simvol;
    }

public:
    MashinaTyuringa(const string& lenta, const vector<Pravilo>& tablica)
        : pravila(tablica) {
        for (size_t i = 0; i < lenta.size(); ++i) {
            if (lenta[i] != '_') yacheyki[static_cast<int>(i)] = lenta[i];
        }
    }

    string soderzhimoe() const {
        if (yacheyki.empty()) return "";
        string rezultat;
        int nachalo = yacheyki.begin()->first;
        int konec = yacheyki.rbegin()->first;
        for (int i = nachalo; i <= konec; ++i) {
            auto it = yacheyki.find(i);
            rezultat += it == yacheyki.end() ? '_' : it->second;
        }
        return rezultat;
    }

    Rezultat vypolnit(bool pokazat_shagi = false, int limit = 10000) {
        for (int shag = 0; shag < limit; ++shag) {
            if (sostoyanie == "q_accept" || sostoyanie == "q_reject")
                return {sostoyanie == "q_accept", soderzhimoe(), shag, sostoyanie};
            char tekushchiy = prochitat();
            if (pokazat_shagi) {
                cout << "Шаг " << shag << ": " << sostoyanie
                     << ", позиция " << golovka << ", символ " << tekushchiy
                     << ", лента: " << soderzhimoe() << '\n';
            }
            bool est_pravilo = false;
            for (const Pravilo& pravilo : pravila) {
                if (pravilo.sostoyanie == sostoyanie && pravilo.simvol == tekushchiy) {
                    zapisat(pravilo.zapis);
                    golovka += pravilo.sdvig;
                    sostoyanie = pravilo.sleduyushchee;
                    est_pravilo = true;
                    break;
                }
            }
            if (!est_pravilo) return {false, soderzhimoe(), shag, "q_reject"};
        }
        throw runtime_error("Превышен лимит шагов машины Тьюринга");
    }
};

vector<Pravilo> sostavit_pravila(int zadanie) {
    vector<Pravilo> p;
    if (zadanie == 1) { // Инверсия битов
        p = {{"q0", '0', '1', 1, "q0"},
             {"q0", '1', '0', 1, "q0"},
             {"q0", '_', '_', 0, "q_accept"}};
    } else if (zadanie == 2) { // Сложение унарных чисел
        p = {{"q0", '1', '1', 1, "q0"},
             {"q0", '+', '1', 1, "q_proverka"},
             {"q_proverka", '1', '1', 1, "q_proverka"},
             {"q_proverka", '_', '_', -1, "q_ubrat"},
             {"q_ubrat", '1', '_', 0, "q_accept"}};
    } else if (zadanie == 3) { // Последний бит становится первым
        p = {{"q0", '0', '0', 1, "q0"},
             {"q0", '1', '1', 1, "q0"},
             {"q0", '_', '_', -1, "q_vzyat"},
             {"q_vzyat", '0', '_', -1, "q_vernutsya0"},
             {"q_vzyat", '1', '_', -1, "q_vernutsya1"},
             {"q_vzyat", '_', '_', 0, "q_accept"},
             {"q_vernutsya0", '0', '0', -1, "q_vernutsya0"},
             {"q_vernutsya0", '1', '1', -1, "q_vernutsya0"},
             {"q_vernutsya0", '_', '0', 0, "q_accept"},
             {"q_vernutsya1", '0', '0', -1, "q_vernutsya1"},
             {"q_vernutsya1", '1', '1', -1, "q_vernutsya1"},
             {"q_vernutsya1", '_', '1', 0, "q_accept"}};
    } else if (zadanie == 4) { // Проверка двоичного палиндрома
        p = {{"q0", 'X', 'X', 1, "q0"},
             {"q0", '0', 'X', 1, "q_poisk0"},
             {"q0", '1', 'X', 1, "q_poisk1"},
             {"q0", '_', '_', 0, "q_accept"}};
        for (char c : {'0', '1', 'X'}) {
            p.push_back({"q_poisk0", c, c, 1, "q_poisk0"});
            p.push_back({"q_poisk1", c, c, 1, "q_poisk1"});
        }
        p.push_back({"q_poisk0", '_', '_', -1, "q_sravnit0"});
        p.push_back({"q_poisk1", '_', '_', -1, "q_sravnit1"});
        p.push_back({"q_sravnit0", 'X', 'X', -1, "q_sravnit0"});
        p.push_back({"q_sravnit1", 'X', 'X', -1, "q_sravnit1"});
        p.push_back({"q_sravnit0", '0', 'X', -1, "q_nazad"});
        p.push_back({"q_sravnit1", '1', 'X', -1, "q_nazad"});
        p.push_back({"q_sravnit0", '1', '1', 0, "q_reject"});
        p.push_back({"q_sravnit1", '0', '0', 0, "q_reject"});
        p.push_back({"q_sravnit0", '_', '_', 0, "q_accept"});
        p.push_back({"q_sravnit1", '_', '_', 0, "q_accept"});
        for (char c : {'0', '1', 'X'})
            p.push_back({"q_nazad", c, c, -1, "q_nazad"});
        p.push_back({"q_nazad", '_', '_', 1, "q0"});
    }
    return p;
}

bool proverit_vvod(int zadanie, const string& lenta) {
    if (lenta.size() > 80) return false;
    if (zadanie == 2) {
        size_t plus = lenta.find('+');
        if (plus == string::npos || plus == 0 || plus == lenta.size() - 1 ||
            lenta.find('+', plus + 1) != string::npos) return false;
        for (char c : lenta) if (c != '1' && c != '+') return false;
        return true;
    }
    for (char c : lenta) if (c != '0' && c != '1') return false;
    return true;
}

bool samoproverka() {
    struct Test { int zadanie; string vhod; string ozhidaemoe; bool uspeh; };
    const vector<Test> testy = {
        {1, "10110", "01001", true}, {1, "", "", true},
        {2, "111+11", "11111", true}, {2, "1+1", "11", true},
        {3, "1101001", "1110100", true}, {3, "0", "0", true},
        {3, "", "", true}, {4, "10101", "XXXXX", true},
        {4, "1001", "XXXX", true}, {4, "10110", "", false},
        {4, "0", "X", true}, {4, "", "", true}
    };
    for (const Test& t : testy) {
        Rezultat r = MashinaTyuringa(t.vhod, sostavit_pravila(t.zadanie)).vypolnit();
        if (r.prinyato != t.uspeh || (t.uspeh && r.lenta != t.ozhidaemoe)) {
            cerr << "Ошибка теста: режим " << t.zadanie << ", ввод " << t.vhod
                 << ", получено " << r.lenta << "\n";
            return false;
        }
    }
    cout << "Все 12 тестов пройдены.\n";
    return true;
}

int main(int argc, char* argv[]) {
    if (argc == 2 && string(argv[1]) == "--self-test")
        return samoproverka() ? 0 : 1;
    int zadanie = 0;
    string lenta;
    bool shagovyy_rezhim = false;
    if (argc >= 3) {
        try { zadanie = stoi(argv[1]); }
        catch (...) { cerr << "Номер режима должен быть числом от 1 до 4\n"; return 1; }
        lenta = argv[2];
        if (argc >= 4) shagovyy_rezhim = string(argv[3]) == "--trace";
    } else {
        cout << "Машина Тьюринга (вариант демонстрационных заданий)\n"
             << "1. Инверсия двоичного числа\n"
             << "2. Сложение унарных чисел\n"
             << "3. Перенос последнего бита в начало\n"
             << "4. Проверка двоичного палиндрома\n"
             << "Выберите режим (1–4): ";
        if (!(cin >> zadanie)) return 1;
        cout << "Введите ленту (например, 10110 или 111+11): ";
        if (!(cin >> lenta)) return 1;
        cout << "Показывать шаги? (1 — да, 0 — нет): ";
        int otvet = 0;
        if (!(cin >> otvet)) return 1;
        shagovyy_rezhim = otvet == 1;
    }
    if (zadanie < 1 || zadanie > 4 || !proverit_vvod(zadanie, lenta)) {
        cerr << "Ошибка: некорректный режим или входная лента\n";
        return 1;
    }
    try {
        Rezultat r = MashinaTyuringa(lenta, sostavit_pravila(zadanie))
                          .vypolnit(shagovyy_rezhim);
        cout << "Исходная лента: " << (lenta.empty() ? "(пусто)" : lenta) << '\n';
        if (zadanie == 4)
            cout << (r.prinyato ? "Строка — палиндром" : "Строка — не палиндром") << '\n';
        else
            cout << "Результат: " << (r.lenta.empty() ? "(пусто)" : r.lenta) << '\n';
        cout << "Состояние: " << r.sostoyanie << ", шагов: " << r.shagi << '\n';
        return r.prinyato ? 0 : 2;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << '\n';
        return 1;
    }
}
