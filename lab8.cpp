#include <iostream>
#include <sstream>
#include <cctype>
#include <cstring>
using namespace std;

// ввід числа з діапазону [min, max]; відхиляються літери, "5abc", порожній ввід та числа з нулем на початку ("05")
template <typename T>
T inputNumber(T min, T max)
{
    char buf[255];
    T x = 0;

    while (true)
    {
        cin.getline(buf, 255);
        if (cin.fail())                                    // рядок задовгий
        {
            cin.clear();
            cin.ignore(1000, '\n');
        }

        istringstream in(buf);                             // розбираємо рядок як число
        bool startZero = buf[0] == '0' && isdigit(buf[1]);   // "05", "007"; а "0" та "0.5" дозволені

        if (!startZero && (in >> x) && in.peek() == EOF && x >= min && x <= max)  // після числа нічого не має бути
            return x;

        cout << "Помилка! Введіть число від " << min << " до " << max << ": ";
    }
}

// Варіант 5. БІБЛІОТЕКА: ім'я – char*, автор – char*, вартість – float
class Library
{
public:
    Library() : Library("", "", 0) {}                                  // дефолтний конструктор

    Library(const char* n, const char* a, float c)                     // конструктор-ініціалізатор
        : name(copy(n)), author(copy(a)), cost(c) { ++count; }

    Library(const Library& o) : Library(o.name, o.author, o.cost) {}   // конструктор копіювання

    ~Library() { delete[] name; delete[] author; --count; }            // деструктор

    Library& operator=(const Library& o)                               // оператор присвоєння
    {
        if (this != &o)                                                // захист від a = a
        {
            setName(o.name);
            setAuthor(o.author);
            cost = o.cost;
        }
        return *this;
    }

    // аксесори
    const char* getName() const   { return name; }
    const char* getAuthor() const { return author; }
    float getCost() const         { return cost; }
    static int getCount()         { return count; }

    // модифікатори (нова копія створюється до видалення старої)
    void setName(const char* s)   { char* t = copy(s); delete[] name; name = t; }
    void setAuthor(const char* s) { char* t = copy(s); delete[] author; author = t; }
    void setCost(float c)         { if (c >= 0) cost = c; }            // вартість не може бути від'ємною

    void input()
    {
        char buf[255];

        cout << "Назва: ";
        cin.getline(buf, 255);
        setName(buf);

        cout << "Автор: ";
        cin.getline(buf, 255);
        setAuthor(buf);

        cout << "Вартість (0-100000): ";
        cost = inputNumber(0.0f, 100000.0f);
    }

    void print() const
    {
        cout << "\"" << name << "\", " << author << ", " << cost << " грн\n";
    }

private:
    static char* copy(const char* s) { return strcpy(new char[strlen(s) + 1], s); }  // динамічна копія рядка

    char* name;
    char* author;
    float cost;
    static int count;                                                  // кількість створених об'єктів
};

int Library::count = 0;                                                // ініціалізація static змінної

int main()
{
    // 1. об'єкти у стеку
    Library lib1("Кобзар", "Тарас Шевченко", 250.5f);
    Library lib2 = lib1;                       // конструктор копіювання
    Library lib3;
    lib3 = lib1;                               // оператор присвоєння

    lib2.setName("Заповіт");                   // змінюємо копію: lib1 і lib3 мають лишитись без змін
    lib2.setCost(-5);                          // від'ємна вартість ігнорується

    cout << "Об'єкти у стеку:\n";
    lib1.print();
    lib2.print();
    lib3.print();

    // 2. об'єкт у динамічній пам'яті
    Library* p = new Library("Лісова пісня", "Леся Українка", 180);
    cout << "\nДинамічний об'єкт:\n";
    p->print();
    delete p;

    // 3. лічильник і деструктор
    cout << "\nОб'єктів зараз: " << Library::getCount() << endl;
    {
        Library temp("Тимчасова", "Автор", 1);
        cout << "У блоці: " << Library::getCount() << endl;
    }
    cout << "Після блоку: " << Library::getCount() << endl;

    // 4. динамічний масив об'єктів
    cout << "\nСкільки книг ввести (1-10): ";
    int n = inputNumber(1, 10);
    Library* books = new Library[n];

    for (int i = 0; i < n; i++)
    {
        cout << "\nКнига " << i + 1 << ":\n";
        books[i].input();
    }

    float sum = 0;
    cout << "\nУсі книги:\n";
    for (int i = 0; i < n; i++)
    {
        books[i].print();
        sum += books[i].getCost();
    }
    cout << "Загальна вартість: " << sum << " грн\n";
    cout << "Об'єктів зараз: " << Library::getCount() << endl;

    delete[] books;
    return 0;
}
