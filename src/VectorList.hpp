#pragma once
#include "IList.hpp"
#include <vector>
#include <algorithm>

template <class T>
class VectorList : public IList<T> {
  std::vector<T> v;

public:
  VectorList() = default;
  explicit VectorList(std::initializer_list<T> il) : v(il) {}

  int  size() const override { return static_cast<int>(v.size()); }
  bool empty() const override { return v.empty(); }

  T&       at(int i) override { return v.at(static_cast<size_t>(i)); }
  const T& at(int i) const override { return v.at(static_cast<size_t>(i)); }

  void push_front(const T& x) override { v.insert(v.begin(), x); }
  void push_back (const T& x) override { v.push_back(x); }

  void insert(int i, const T& x) override {
    if (i < 0 || i > size()) throw std::out_of_range("insert");
    v.insert(v.begin() + i, x);
  }

  void erase(int i) override {
    if (i < 0 || i >= size()) throw std::out_of_range("erase");
    v.erase(v.begin() + i);
  }

  void swap(int i, int j) override {
    if (i < 0 || j < 0 || i >= size() || j >= size()) throw std::out_of_range("swap");
    std::swap(v[static_cast<size_t>(i)], v[static_cast<size_t>(j)]);
  }
};
