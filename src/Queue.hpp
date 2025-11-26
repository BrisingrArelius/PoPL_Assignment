#pragma once
#include "IList.hpp"
#include <memory>
#include <stdexcept>

template <class T>
class Queue {
  std::unique_ptr<IList<T>> list;
public:
  explicit Queue(std::unique_ptr<IList<T>> p) : list(std::move(p)) {}

  void enqueue(const T& x) { list->push_back(x); }

  void dequeue() {
    if (list->empty()) throw std::underflow_error("Queue::dequeue");
    list->erase(0);
  }

  T& front() {
    if (list->empty()) throw std::underflow_error("Queue::front");
    return list->at(0);
  }

  bool empty() const { return list->empty(); }
  int  size() const { return list->size(); }
};
