# alglibcpp

# Sparse Table

A lightweight, header-only C++ library for fast range queries using a Sparse Table.

## Features

- **O(1) queries** after O(n log n) preprocessing
- **Custom aggregators** (max, min, gcd, etc.)
- **Compile-time checks** for Random Access iterators
- **Header-only** — just `#include` and use

## Usage

```cpp
#include "sparse_table.hpp"
#include <vector>

std::vector<int> arr = {3, 1, 4, 1, 5, 9};

// Default: Maximum
auto st = algo::make_sparse_table(arr.begin(), arr.end());
st.query(1, 4); // Returns 5

// Custom: GCD
struct GCD { int operator()(int a, int b) const { return std::gcd(a, b); } };
auto st_gcd = algo::make_sparse_table(arr.begin(), arr.end(), GCD());