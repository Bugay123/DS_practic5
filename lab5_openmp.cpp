#include <iostream>
#include <omp.h>
using namespace std;

// === Приклад 1: Розподіл ітерацій між потоками ===
void example1() {
    cout << "\n=== Приклад 1: Розподіл ітерацій між потоками ===" << endl;
    int n = 9;

    #pragma omp parallel shared(n)
    {
        #pragma omp for
        for (int i = 0; i < n; i++) {
            cout << "Thread " << omp_get_thread_num()
                 << " executes loop iteration " << i << endl;
        }
    }
}

// === Приклад 2: Власна програма з #pragma omp for ===
void example2() {
    cout << "\n=== Приклад 2: Підрахунок квадратів чисел паралельно ===" << endl;
    const int n = 12;
    int results[n];

    // Виконуємо обчислення квадратів чисел паралельно
    #pragma omp parallel for shared(results)
    for (int i = 0; i < n; i++) {
        results[i] = i * i;
        cout << "Thread " << omp_get_thread_num()
             << " computes square of " << i
             << " = " << results[i] << endl;
    }

    // Виведення результатів у головному потоці
    cout << "\nSquares of numbers from 0 to " << n - 1 << ": ";
    for (int i = 0; i < n; i++) cout << results[i] << " ";
    cout << endl;
}

// === Основна програма ===
int main() {
    cout << "Практична робота №5 — OpenMP: Розподіл роботи між потоками\n";
    double start = omp_get_wtime();

    example1();
    example2();

    double end = omp_get_wtime();
    cout << "\nЗагальний час виконання: " << (end - start) << " секунд." << endl;
    cout << "Точність таймера: " << omp_get_wtick() << " секунд." << endl;

    // Теоретичні питання
    cout << "\n=== Відповіді на питання ===" << endl;
    cout << "3. omp_get_thread_num() і omp_get_num_threads() можуть повертати однакові значення\n"
            "   лише у випадку, якщо кількість потоків = 1 (послідовне виконання)." << endl;

    cout << "4. Без директиви for ітерації не будуть автоматично розподілені між потоками.\n"
            "   Це можна реалізувати вручну, але не ефективно." << endl;

    cout << "5. Кожна директива for розподіляє лише один цикл. Для кількох циклів — потрібні кілька директив." << endl;

    cout << "6. При статичному розподілі всі потоки отримують однакову кількість ітерацій,\n"
            "   якщо n кратне числу потоків." << endl;

    cout << "7. Ітерації можуть потрапити до різних потоків при методах dynamic або guided,\n"
            "   коли планування виконується під час роботи." << endl;

    return 0;
}
