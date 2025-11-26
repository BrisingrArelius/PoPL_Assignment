#pragma once
#include "IList.hpp"
#include <memory>
#include <stdexcept>

template <class T>
class Deque
{
  std::unique_ptr<IList<T>> list;

public:
  explicit Deque(std::unique_ptr<IList<T>> p) : list(std::move(p)) {}

  void push_front(const T &x) { list->push_front(x); }
  void push_back(const T &x) { list->push_back(x); }

  void pop_front()
  {
    if (list->empty())
      throw std::underflow_error("Deque::pop_front");
    list->erase(0);
  }
  void pop_back()
  {
    if (list->empty())
      throw std::underflow_error("Deque::pop_back");
    list->erase(list->size() - 1);
  }

  T &front()
  {
    if (list->empty())
      throw std::underflow_error("Deque::front");
    return list->at(0);
  }
  T &back()
  {
    if (list->empty())
      throw std::underflow_error("Deque::back");
    return list->at(list->size() - 1);
  }

  bool empty() const { return list->empty(); }
  int size() const { return list->size(); }
};
