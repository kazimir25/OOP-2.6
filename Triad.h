#pragma once
#include <string>
#include <iostream>

class Triad {
private:
    double first, second, third;
    static int count;

public:
    Triad();
    Triad(double f, double s, double t);
    Triad(const Triad& o);
    ~Triad();

    static int getCount();

    // Гетери / сетери (inline)
    double getFirst()  const { return first; }
    double getSecond() const { return second; }
    double getThird()  const { return third; }
    void setFirst(double f) { first = f; }
    void setSecond(double s) { second = s; }
    void setThird(double t) { third = t; }

    std::string toString() const;

    // Методи класу: присвоєння, приведення типу, унарні оператори
    Triad& operator=(const Triad& o);
    explicit operator std::string() const;

    Triad& operator++();    Triad operator++(int);
    Triad& operator--();    Triad operator--(int);

    Triad& operator+=(const Triad& o);
    Triad& operator-=(const Triad& o);
    Triad& operator*=(double k);
    Triad& operator/=(double k);

    // Дружні функції: бінарні оператори та ввід/вивід
    friend std::ostream& operator<<(std::ostream& os, const Triad& t);
    friend std::istream& operator>>(std::istream& is, Triad& t);

    friend Triad operator+(const Triad& a, const Triad& b);
    friend Triad operator-(const Triad& a, const Triad& b);

    friend bool operator==(const Triad& a, const Triad& b);
    friend bool operator!=(const Triad& a, const Triad& b);
    friend bool operator< (const Triad& a, const Triad& b);
    friend bool operator> (const Triad& a, const Triad& b);
    friend bool operator<=(const Triad& a, const Triad& b);
    friend bool operator>=(const Triad& a, const Triad& b);

    // Вкладений клас Time 
    class Time {
    private:
        Triad* value;
        static int count;

        static void validate(double h, double m, double s);
        int  toSeconds()      const;   // {г,хв,с} → секунди від початку доби
        void fromSeconds(int total);   // секунди → {г,хв,с}

    public:
        Time();
        Time(double h, double m, double s);
        Time(const Triad& t);
        Time(const Time& o);
        ~Time();

        static int getCount();

        // Гетери / сетери (inline)
        double getHours()   const { return value->getFirst(); }
        double getMinutes() const { return value->getSecond(); }
        double getSeconds() const { return value->getThird(); }
        Triad  getValue()   const { return *value; }

        void setHours(double h);
        void setMinutes(double m);
        void setSeconds(double s);
        void setValue(const Triad& t);

        std::string toString() const;

        // Методи класу
        Time& operator=(const Time& o);
        explicit operator std::string() const;

        Time& operator++();    Time operator++(int);
        Time& operator--();    Time operator--(int);

        Time& operator+=(int sec);
        Time& operator-=(int sec);

        // Дружні функції
        friend std::ostream& operator<<(std::ostream& os, const Triad::Time& t);
        friend std::istream& operator>>(std::istream& is, Triad::Time& t);

        friend bool operator==(const Triad::Time& a, const Triad::Time& b);
        friend bool operator!=(const Triad::Time& a, const Triad::Time& b);
        friend bool operator< (const Triad::Time& a, const Triad::Time& b);
        friend bool operator> (const Triad::Time& a, const Triad::Time& b);
        friend bool operator<=(const Triad::Time& a, const Triad::Time& b);
        friend bool operator>=(const Triad::Time& a, const Triad::Time& b);
    };
};