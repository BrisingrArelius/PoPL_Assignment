#pragma once
#include <stdexcept>
#include <utility>

template <class T>
struct IList {
  virtual ~IList() = default;

  // Core API
  virtual int  size() const = 0;
  virtual bool empty() const { return size() == 0; }

  // Random access (index must be in [0, size()))
  virtual T&       at(int i) = 0;
  virtual const T& at(int i) const = 0;

  // Modifiers
  virtual void push_front(const T& x) = 0;
  virtual void push_back (const T& x) = 0;
  virtual void insert(int i, const T& x) = 0; // 0..size()
  virtual void erase (int i) = 0;             // 0..size()-1
  virtual void swap  (int i, int j) = 0;      // bounds-checked in impl
};
