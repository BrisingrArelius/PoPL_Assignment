#pragma once
#include "IList.hpp"
#include <memory>
#include <stdexcept>

// Binary heap using 0-based indexes over IList<T> (needs at(), swap(), push_back(), erase(size-1))
template <class T, class Comp = std::less<T>>
class PriQueue {
  std::unique_ptr<IList<T>> list; // should be random-access friendly (VectorList or RingBufferList)
  Comp comp;

  static int parent(int i) { return (i - 1) / 2; }
  static int left  (int i) { return 2 * i + 1; }
  static int right (int i) { return 2 * i + 2; }

  // Sift up at index i
  void heapify_up(int i) {
    while (i > 0) {
      int p = parent(i);
      // If comp(child, parent) is true, child should be "above" parent (min-heap by default if Comp=less)
      if (!comp(list->at(i), list->at(p))) break;
      list->swap(i, p);
      i = p;
    }
  }

  // Sift down at index i
  void heapify_down(int i) {
    int n = list->size();
    while (true) {
      int l = left(i), r = right(i), best = i;
      if (l < n && comp(list->at(l), list->at(best))) best = l;
      if (r < n && comp(list->at(r), list->at(best))) best = r;
      if (best == i) break;
      list->swap(i, best);
      i = best;
    }
  }

public:
  explicit PriQueue(std::unique_ptr<IList<T>> p, Comp c = Comp{})
      : list(std::move(p)), comp(std::move(c)) {}

  void push(const T& x) {
    list->push_back(x);
    heapify_up(list->size() - 1);
  }

  void pop() {
    if (list->empty()) throw std::underflow_error("PriQueue::pop");
    int n = list->size();
    list->swap(0, n - 1);
    list->erase(n - 1);
    if (!list->empty()) heapify_down(0);
  }

  const T& top() const {
    if (list->empty()) throw std::underflow_error("PriQueue::top");
    return list->at(0);
  }

  bool empty() const { return list->empty(); }
  int  size()  const { return list->size(); }
};
