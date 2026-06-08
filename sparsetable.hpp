#pragma once

#include <algorithm>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace algo {

// Структура-заглушка для функции по умолчанию (максимум)
struct DefaultMax {
  template <typename T>
  T operator()(const T& a, const T& b) const {
    return std::max(a, b);
  }
};

template <typename Iterator, typename Combine = DefaultMax>
class SparseTable {
 public:
  // Извлекаем тип значения, на который ссылается итератор
  using ValueType = typename std::iterator_traits<Iterator>::value_type;
  // Извлекаем категорию итератора
  using IterCategory =
      typename std::iterator_traits<Iterator>::iterator_category;

  // ПРОВЕРКА НА ЭТАПЕ КОМПИЛЯЦИИ:
  // Если итератор не является Random Access Iterator, компилятор выдаст ошибку.
  static_assert(
      std::is_base_of<std::random_access_iterator_tag, IterCategory>::value,
      "SparseTable requires Random Access Iterators (e.g., "
      "std::vector::iterator, raw pointers). "
      "Iterators like std::list::iterator or std::forward_list::iterator are "
      "not supported.");

 private:
  std::vector<std::vector<ValueType>> table_;
  std::vector<int> log_table_;
  Combine combine_;

 public:
  /**
   * @brief Конструктор таблицы разреженных данных
   * @param begin Итератор на начало диапазона
   * @param end Итератор на конец диапазона (не включительно)
   * @param combine Функция агрегации. По умолчанию ищет максимум.
   */
  SparseTable(Iterator begin, Iterator end, Combine combine = Combine())
      : combine_(combine) {
    int n = std::distance(begin, end);
    if (n == 0) return;

    // 1. Предподсчет логарифмов (сколько раз можно поделить на 2)
    log_table_.assign(n + 1, 0);
    for (int i = 2; i <= n; ++i) {
      log_table_[i] = log_table_[i / 2] + 1;
    }

    // 2. Инициализация самой таблицы
    int max_log = log_table_[n] + 1;
    table_.assign(max_log, std::vector<ValueType>(n));

    // Нулевой уровень — просто копируем значения из итераторов
    auto it = begin;
    for (int i = 0; i < n; ++i, ++it) {
      table_[0][i] = *it;
    }

    // 3. Построение таблицы (динамика)
    for (int j = 1; j < max_log; ++j) {
      int len = 1 << j;
      int half = 1 << (j - 1);
      for (int i = 0; i + len <= n; ++i) {
        table_[j][i] = combine_(table_[j - 1][i], table_[j - 1][i + half]);
      }
    }
  }

  /**
   * @brief Запрос агрегированного значения на отрезке
   * @param l Левая граница (индекс, включительно, 0-based)
   * @param r Правая граница (индекс, включительно, 0-based)
   * @return Результат применения функции combine ко всем элементам в [l, r]
   */
  ValueType query(int l, int r) const {
    if (l > r) {
      throw std::invalid_argument(
          "SparseTable query: left bound cannot be greater than right bound.");
    }

    int len = r - l + 1;
    int k = log_table_[len];

    // Благодаря идемпотентности функции (например, max(a,a)=a),
    // мы можем просто взять два перекрывающихся отрезка длиной 2^k
    return combine_(table_[k][l], table_[k][r - (1 << k) + 1]);
  }

  // Геттер для получения размера исходного массива (на случай, если
  // понадобится)
  size_t size() const { return table_.empty() ? 0 : table_[0].size(); }
};

// Вспомогательная функция для автоматического вывода типов (C++17 deduction
// guides аналог)
template <typename Iterator, typename Combine = DefaultMax>
auto make_sparse_table(Iterator begin, Iterator end,
                       Combine combine = Combine()) {
  return SparseTable<Iterator, Combine>(begin, end, combine);
}

}  // namespace algo