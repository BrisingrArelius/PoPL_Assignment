#pragma once
#include "IList.hpp"
#include <stdexcept>
#include <utility>

template <class T>
class LinkedList : public IList<T> {
  struct Node {
    T val;
    Node* prev{nullptr};
    Node* next{nullptr};
    explicit Node(const T& v): val(v) {}
  };

  Node* head{nullptr};
  Node* tail{nullptr};
  int   n{0};

  Node* node_at(int i) const {
    if (i < 0 || i >= n) throw std::out_of_range("at");
    // pick direction for O(min(i, n-i)) traversal
    Node* cur;
    if (i <= n/2) {
      cur = head;
      for (int k = 0; k < i; ++k) cur = cur->next;
    } else {
      cur = tail;
      for (int k = n-1; k > i; --k) cur = cur->prev;
    }
    return cur;
  }

  void insert_before(Node* pos, Node* nu) {
    if (!pos) { // insert at end as empty?
      if (!head) head = tail = nu;
      else { // append
        tail->next = nu; nu->prev = tail; tail = nu;
      }
      ++n; return;
    }
    Node* p = pos->prev;
    nu->next = pos; nu->prev = p;
    pos->prev = nu;
    if (p) p->next = nu; else head = nu;
    ++n;
  }

  void unlink_and_delete(Node* x) {
    Node* p = x->prev;
    Node* q = x->next;
    if (p) p->next = q; else head = q;
    if (q) q->prev = p; else tail = p;
    delete x; --n;
  }

public:
  LinkedList() = default;
  LinkedList(const LinkedList&) = delete;
  LinkedList& operator=(const LinkedList&) = delete;

  ~LinkedList() override {
    Node* cur = head;
    while (cur) { Node* nxt = cur->next; delete cur; cur = nxt; }
  }

  int  size() const override { return n; }
  bool empty() const override { return n == 0; }

  T& at(int i) override { return node_at(i)->val; }
  const T& at(int i) const override { return node_at(i)->val; }

  void push_front(const T& x) override {
    Node* nu = new Node(x);
    if (!head) { head = tail = nu; }
    else { nu->next = head; head->prev = nu; head = nu; }
    ++n;
  }

  void push_back(const T& x) override {
    Node* nu = new Node(x);
    if (!tail) { head = tail = nu; }
    else { tail->next = nu; nu->prev = tail; tail = nu; }
    ++n;
  }

  void insert(int i, const T& x) override {
    if (i < 0 || i > n) throw std::out_of_range("insert");
    if (i == n) { push_back(x); return; }
    insert_before(node_at(i), new Node(x));
  }

  void erase(int i) override {
    unlink_and_delete(node_at(i));
  }

  void swap(int i, int j) override {
    if (i < 0 || j < 0 || i >= n || j >= n) throw std::out_of_range("swap");
    if (i == j) return;
    T tmp = node_at(i)->val;
    node_at(i)->val = node_at(j)->val;
    node_at(j)->val = tmp;
  }
};
