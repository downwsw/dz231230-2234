#include <iostream>
#include <cstring>
using namespace std;

class String {
private:
    char* str;
    int len;

public:
    // Конструктор по замовчуванню
    String() {
        len = 0;
        str = new char[1];
        str[0] = '\0';
    }

    // Конструктор з параметром
    String(const char* s) {
        if (s == nullptr) {
            len = 0;
            str = new char[1];
            str[0] = '\0';
        }
        else {
            len = strlen(s);
            str = new char[len + 1];
            strcpy(str, s);
        }
    }

    // Конструктор копіювання
    String(const String& other) {
        len = other.len;
        str = new char[len + 1];
        strcpy(str, other.str);
    }

    // Деструктор
    ~String() {
        delete[] str;
    }

    // Отримати довжину рядка
    int getLength() const {
        return len;
    }

    // Отримати рядок
    char* getString() {
        return str;
    }

    // Отримати рядок у форматі const char*
    const char* getCString() const {
        return str;
    }

    // Перевантаження оператора +
    String operator+(const String& other) const {
        String result;
        delete[] result.str; // видаляємо старий

        result.len = len + other.len;
        result.str = new char[result.len + 1];

        strcpy(result.str, str);
        strcat(result.str, other.str);

        return result;
    }

    // Перевантаження оператора =
    String& operator=(const String& other) {
        if (this != &other) { // перевірка на самоприсвоєння
            delete[] str;
            len = other.len;
            str = new char[len + 1];
            strcpy(str, other.str);
        }
        return *this;
    }

    // Для виведення
    friend ostream& operator<<(ostream& out, const String& s) {
        out << s.str;
        return out;
    }
};

int main() {
    // Тестуємо наш клас
    String s1("Привіт");
    String s2(" світ!");

    cout << "Перший рядок: " << s1 << endl;
    cout << "Другий рядок: " << s2 << endl;
    cout << "Довжина першого: " << s1.getLength() << endl;

    // Конкатенація
    String s3 = s1 + s2;
    cout << "Об'єднаний рядок: " << s3 << endl;
    cout << "Довжина об'єднаного: " << s3.getLength() << endl;

    // Тестуємо конструктор копіювання
    String s4 = s1;
    cout << "Скопійований рядок: " << s4 << endl;

    // Тестуємо getCString()
    const char* cstr = s1.getCString();
    cout << "Як const char*: " << cstr << endl;

    return 0;
}