#include <iostream>
#include <string>
#include "Triad.h"
#include <Windows.h>
using namespace std;

// Виводить результати всіх 6 операцій порівняння для Triad
void cmpTriad(const Triad& a, const Triad& b) {
    cout << "  " << a << " == " << b << " : " << boolalpha << (a == b) << "\n";
    cout << "  " << a << " != " << b << " : " << (a != b) << "\n";
    cout << "  " << a << " <  " << b << " : " << (a < b) << "\n";
    cout << "  " << a << " >  " << b << " : " << (a > b) << "\n";
    cout << "  " << a << " <= " << b << " : " << (a <= b) << "\n";
    cout << "  " << a << " >= " << b << " : " << (a >= b) << "\n";
}

// Виводить результати всіх 6 операцій порівняння для Time
void cmpTime(const Triad::Time& a, const Triad::Time& b) {
    cout << "  " << a << " == " << b << " : " << boolalpha << (a == b) << "\n";
    cout << "  " << a << " != " << b << " : " << (a != b) << "\n";
    cout << "  " << a << " <  " << b << " : " << (a < b) << "\n";
    cout << "  " << a << " >  " << b << " : " << (a > b) << "\n";
    cout << "  " << a << " <= " << b << " : " << (a <= b) << "\n";
    cout << "  " << a << " >= " << b << " : " << (a >= b) << "\n";
}

// Розмір з pack(1) і без нього
#pragma pack(push, 1)
struct TriadPacked { double a, b, c; };
#pragma pack(pop)
struct TriadNormal { double a, b, c; };

int main() {

    SetConsoleCP(CP_UTF8);

    // sizeof 
    cout << "=== sizeof ===\n";
    cout << "  Triad        : " << sizeof(Triad) << " bytes\n";
    cout << "  Triad::Time  : " << sizeof(Triad::Time) << " bytes\n";
    cout << "  TriadNormal  : " << sizeof(TriadNormal) << " bytes\n";
    cout << "  TriadPacked  : " << sizeof(TriadPacked) << " bytes\n\n";

    // 1. Конструктори Triad
    cout << "=== 1. Конструктори Triad ===\n";
    Triad t1;                           // без аргументів
    t1.setFirst(5); t1.setSecond(3); t1.setThird(7);
    Triad t2(5, 3, 9);                  // ініціалізації
    Triad t3(t2);                       // копіювання
    Triad t4 = t1;                      // operator=
    cout << "  t1=" << t1 << "  t2=" << t2 << "  t3=" << t3 << "  t4=" << t4 << "\n\n";

    // 2. Оператори Triad 
    cout << "=== 2. Оператори Triad ===\n";

    cout << "-- Порівняння --\n";
    cmpTriad(t1, t2);

    cout << "\n-- Арифметика --\n";
    cout << "  t1+t2=" << t1 + t2 << "  t2-t1=" << t2 - t1 << "\n";
    Triad tx(2, 4, 6);
    tx *= 3;  cout << "  (2,4,6)*=3 => " << tx << "\n";
    tx /= 3;  cout << "  /=3        => " << tx << "\n";
    tx += t1; cout << "  +=t1       => " << tx << "\n";

    cout << "\n-- Інкремент / декремент --\n";
    Triad ti(10, 20, 30);
    cout << "  ti=" << ti << "  ++ti=" << ++ti << "  ti++=" << ti++ << "  після: " << ti << "\n";
    cout << "  --ti=" << --ti << "  ti--=" << ti-- << "  після: " << ti << "\n";

    cout << "\n-- Приведення типу до рядка --\n";
    cout << "  (string)t1 = \"" << static_cast<string>(t1) << "\"\n";

    // 3. Масив Triad 
    cout << "\n=== 3. Масив Triad ===\n";
    Triad arr[3] = { {1,2,3}, {1,2,5}, {2,0,0} };
    for (int i = 0; i < 3; i++)
        cout << "  arr[" << i << "]=" << arr[i] << "\n";

    // 4. Конструктори Time
    cout << "\n=== 4. Конструктори Triad::Time ===\n";
    Triad::Time tm1;                    // без аргументів
    tm1.setHours(8); tm1.setMinutes(30); tm1.setSeconds(0);
    Triad::Time tm2(14, 45, 20);        // ініціалізації
    Triad::Time tm3(Triad(23, 59, 59)); // з Triad
    Triad::Time tm4(tm2);               // копіювання
    cout << "  tm1=" << tm1 << "  tm2=" << tm2 << "  tm3=" << tm3 << "  tm4=" << tm4 << "\n\n";

    // 5. Оператори Time
    cout << "=== 5. Оператори Triad::Time ===\n";

    cout << "-- Порівняння --\n";
    cmpTime(tm1, tm2);

    cout << "\n-- Складені присвоєння (±N секунд) --\n";
    Triad::Time tc = tm2;               // operator=
    cout << "  tc=" << tc << "  +=70с => ";  tc += 70;  cout << tc << "\n";
    cout << "  tc=" << tc << "  -=3600с => "; tc -= 3600; cout << tc << "\n";

    cout << "\n-- Інкремент / декремент (з переносом через добу) --\n";
    Triad::Time te(23, 59, 58);
    cout << "  te=" << te << "  ++te=" << ++te << "  ++te=" << ++te << "  (переніс!)\n";
    cout << "  --te=" << --te << "  te--=" << te-- << "  після: " << te << "\n";

    cout << "\n-- Приведення типу до рядка --\n";
    cout << "  (string)tm2 = \"" << static_cast<string>(tm2) << "\"\n";

    // 6. Масив Time
    cout << "\n=== 6. Масив Triad::Time ===\n";
    Triad::Time tarr[3] = { {0,0,0}, {12,0,0}, {23,59,59} };
    for (int i = 0; i < 3; i++)
        cout << "  tarr[" << i << "]=" << tarr[i] << "\n";

    // 7. Лічильники живих об'єктів
    cout << "\n=== 7. Лічильники ===\n";
    cout << "  Triad живих : " << Triad::getCount() << "\n";
    cout << "  Time  живих : " << Triad::Time::getCount() << "\n";

    cout << "\n=== Done ===\n";
    return 0;
}