#include "Triad.h"
#include "Triad.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>
using namespace std;

// Статичні поля
int Triad::count = 0;
int Triad::Time::count = 0;

//  Triad
Triad::Triad() : first(0), second(0), third(0) { ++count; }
Triad::Triad(double f, double s, double t) : first(f), second(s), third(t) { ++count; }
Triad::Triad(const Triad& o) : first(o.first), second(o.second), third(o.third) { ++count; }
Triad::~Triad() { --count; }

int Triad::getCount() { return count; }

string Triad::toString() const {
    ostringstream os;
    os << "(" << first << ", " << second << ", " << third << ")";
    return os.str();
}

// Присвоєння
Triad& Triad::operator=(const Triad& o) {
    if (this != &o) { first = o.first; second = o.second; third = o.third; }
    return *this;
}

// Приведення типу
Triad::operator string() const { return toString(); }

// Інкремент / декремент — змінюємо всі три поля на 1
Triad& Triad::operator++() { ++first; ++second; ++third; return *this; }
Triad  Triad::operator++(int) { Triad t(*this); ++(*this); return t; }
Triad& Triad::operator--() { --first; --second; --third; return *this; }
Triad  Triad::operator--(int) { Triad t(*this); --(*this); return t; }

// Складені присвоєння
Triad& Triad::operator+=(const Triad& o) { first += o.first; second += o.second; third += o.third; return *this; }
Triad& Triad::operator-=(const Triad& o) { first -= o.first; second -= o.second; third -= o.third; return *this; }
Triad& Triad::operator*=(double k) { first *= k; second *= k; third *= k; return *this; }
Triad& Triad::operator/=(double k) {
    if (k == 0) throw invalid_argument("Division by zero");
    first /= k; second /= k; third /= k; return *this;
}

// Ввід / вивід
ostream& operator<<(ostream& os, const Triad& t) { return os << t.toString(); }
istream& operator>>(istream& is, Triad& t) {
    cout << "first: ";  is >> t.first;
    cout << "second: "; is >> t.second;
    cout << "third: ";  is >> t.third;
    return is;
}

// Арифметика
Triad operator+(const Triad& a, const Triad& b) { return { a.first + b.first, a.second + b.second, a.third + b.third }; }
Triad operator-(const Triad& a, const Triad& b) { return { a.first - b.first, a.second - b.second, a.third - b.third }; }

// Порівняння (лексикографічне)
bool operator==(const Triad& a, const Triad& b) {
    return a.first == b.first && a.second == b.second && a.third == b.third;
}
bool operator!=(const Triad& a, const Triad& b) { return !(a == b); }
bool operator< (const Triad& a, const Triad& b) {
    if (a.first != b.first)
        return a.first < b.first;
    if (a.second != b.second)
        return a.second < b.second;
    return a.third < b.third;
}
bool operator> (const Triad& a, const Triad& b) { return  b < a; }
bool operator<=(const Triad& a, const Triad& b) { return !(a > b); }
bool operator>=(const Triad& a, const Triad& b) { return !(a < b); }

//  Triad::Time
void Triad::Time::validate(double h, double m, double s) {
    if (h < 0 || h > 23)
        throw invalid_argument("Hours must be 0-23");
    if (m < 0 || m > 59) 
        throw invalid_argument("Minutes must be 0-59");
    if (s < 0 || s > 59) 
        throw invalid_argument("Seconds must be 0-59");
}

// Конвертація: {г,хв,с} <-> секунди від початку доби
int Triad::Time::toSeconds() const {
    return (int)getHours() * 3600 + (int)getMinutes() * 60 + (int)getSeconds();
}
void Triad::Time::fromSeconds(int total) {
    total = ((total % 86400) + 86400) % 86400;   // завжди [0, 86399]
    value->setFirst(total / 3600);
    value->setSecond((total % 3600) / 60);
    value->setThird(total % 60);
}

// Конструктори / деструктор
Triad::Time::Time() : value(new Triad(0, 0, 0)) { ++count; }
Triad::Time::Time(double h, double m, double s) : value(new Triad(0, 0, 0)) {
    validate(h, m, s);
    value->setFirst(h); value->setSecond(m); value->setThird(s);
    ++count;
}
Triad::Time::Time(const Triad& t) : value(new Triad(t)) {
    validate(t.getFirst(), t.getSecond(), t.getThird());
    ++count;
}
Triad::Time::Time(const Time& o) : value(new Triad(*o.value)) { ++count; }
Triad::Time::~Time() { delete value; --count; }

int Triad::Time::getCount() { return count; }

// Сетери з валідацією
void Triad::Time::setHours(double h) {
    validate(h, getMinutes(), getSeconds()); value->setFirst(h); }
void Triad::Time::setMinutes(double m) {
    validate(getHours(), m, getSeconds());   value->setSecond(m); }
void Triad::Time::setSeconds(double s) {
    validate(getHours(), getMinutes(), s);   value->setThird(s); }
void Triad::Time::setValue(const Triad& t) {
    validate(t.getFirst(), t.getSecond(), t.getThird());
    *value = t;
}

string Triad::Time::toString() const {
    ostringstream os;
    os << setfill('0')
        << setw(2) << (int)getHours() << ":"
        << setw(2) << (int)getMinutes() << ":"
        << setw(2) << (int)getSeconds();
    return os.str();
}

// Присвоєння
Triad::Time& Triad::Time::operator=(const Time& o) {
    if (this != &o) *value = *o.value;
    return *this;
}

// Приведення типу
Triad::Time::operator string() const { return toString(); }

// Інкремент / декремент (±1 секунда, автоматичний перенос через добу)
Triad::Time& Triad::Time::operator++() { fromSeconds(toSeconds() + 1); return *this; }
Triad::Time  Triad::Time::operator++(int) { Time t(*this); ++(*this); return t; }
Triad::Time& Triad::Time::operator--() { fromSeconds(toSeconds() - 1); return *this; }
Triad::Time  Triad::Time::operator--(int) { Time t(*this); --(*this); return t; }

// Складені присвоєння (±N секунд)
Triad::Time& Triad::Time::operator+=(int sec) { fromSeconds(toSeconds() + sec); return *this; }
Triad::Time& Triad::Time::operator-=(int sec) { return (*this) += -sec; }

// Ввід / вивід
ostream& operator<<(ostream& os, const Triad::Time& t) {
    return os << t.toString(); }
istream& operator>>(istream& is, Triad::Time& t) {
    double h, m, s;
    while (true) {
        try {
            cout << "Hours [0-23]: ";   is >> h;
            cout << "Minutes [0-59]: "; is >> m;
            cout << "Seconds [0-59]: "; is >> s;
            Triad::Time::validate(h, m, s);
            t.value->setFirst(h); t.value->setSecond(m); t.value->setThird(s);
            return is;
        }
        catch (const invalid_argument& e) {
            cerr << "Error: " << e.what() << ". Try again.\n";
        }
    }
}

// Порівняння
bool operator==(const Triad::Time& a, const Triad::Time& b) { return *a.value == *b.value; }
bool operator!=(const Triad::Time& a, const Triad::Time& b) { return !(a == b); }
bool operator< (const Triad::Time& a, const Triad::Time& b) { return *a.value < *b.value; }
bool operator> (const Triad::Time& a, const Triad::Time& b) { return  b < a; }
bool operator<=(const Triad::Time& a, const Triad::Time& b) { return !(a > b); }
bool operator>=(const Triad::Time& a, const Triad::Time& b) { return !(a < b); }