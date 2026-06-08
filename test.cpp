#include <iostream>
#include <vector>
#include <numeric> // для std::gcd
#include "sparsetable.hpp"

// Пример своей функции дляSparse Table (например, НОД)
struct GCD {
    int operator()(int a, int b) const {
        return std::gcd(a, b);
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::vector<int> arr = {3, 4, 6, 1, 5, 2};
    
    // 1. Создание таблицы для поиска МАКСИМУМА (функция не передается, используется DefaultMax)
    // Компилятор сам поймет, что итератор — Random Access
    auto st_max = algo::make_sparse_table(arr.begin(), arr.end());
    
    std::cout << "Max in [1, 4]: " << st_max.query(1, 4) << "\n"; // Ожидается 6 (элементы 4, 6, 1, 5)

    // 2. Создание таблицы для поиска НОД (передается кастомная структура GCD)
    auto st_gcd = algo::make_sparse_table(arr.begin(), arr.end(), GCD());
    
    std::cout << "GCD in [0, 2]: " << st_gcd.query(0, 2) << "\n"; // Ожидается 1 (НОД от 3, 4, 6)

    // 3. ПРОВЕРКА ОШИБКИ КОМПИЛЯЦИИ (раскомментируйте, чтобы увидеть static_assert в действии)
    /*
    #include <list>
    std::list<int> bad_list = {1, 2, 3};
    // Ошибка! std::list::iterator является Bidirectional, а не Random Access
    auto st_bad = algo::make_sparse_table(bad_list.begin(), bad_list.end()); 
    */

    return 0;
}