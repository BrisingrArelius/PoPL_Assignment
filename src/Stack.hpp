#pragma once
#include "IList.hpp"
#include <memory>
#include <stdexcept>

template <class T>
class Stack {
  std::unique_ptr<IList<T>> list;
public:
  explicit Stack(std::unique_ptr<IList<T>> p) : list(std::move(p)) {}

  void push(const T& x) { list->push_back(x); }

  void pop() {
    if (list->empty()) throw std::underflow_error("Stack::pop");
    list->erase(list->size() - 1);
  }

  T& top() {
    if (list->empty()) throw std::underflow_error("Stack::top");
    return list->at(list->size() - 1);
  }

  bool empty() const { return list->empty(); }
  int  size() const { return list->size(); }
};
