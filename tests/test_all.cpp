#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <functional>

#include "../src/IList.hpp"
#include "../src/VectorList.hpp"
#include "../src/LinkedList.hpp"
#include "../src/Stack.hpp"
#include "../src/Queue.hpp"
#include "../src/Deque.hpp" // If you use Dequeue.hpp, adjust this line
#include "../src/PriQueue.hpp"

static int g_failures = 0;

#define EXPECT_TRUE(expr)                                         \
  do                                                              \
  {                                                               \
    if (!(expr))                                                  \
    {                                                             \
      std::cerr << "[FAIL] " << __FUNCTION__ << " @ " << __LINE__ \
                << " : EXPECT_TRUE(" #expr ")\n";                 \
      ++g_failures;                                               \
    }                                                             \
    else                                                          \
    {                                                             \
      std::cout << "[PASS] " << #expr << "\n";                    \
    }                                                             \
  } while (0)

#define EXPECT_EQ(a, b)                                                                \
  do                                                                                   \
  {                                                                                    \
    auto _va = (a);                                                                    \
    auto _vb = (b);                                                                    \
    if (!((_va) == (_vb)))                                                             \
    {                                                                                  \
      std::cerr << "[FAIL] " << __FUNCTION__ << " @ " << __LINE__                      \
                << " : EXPECT_EQ(" #a ", " #b ") => " << _va << " vs " << _vb << "\n"; \
      ++g_failures;                                                                    \
    }                                                                                  \
    else                                                                               \
    {                                                                                  \
      std::cout << "[PASS] " << #a << " == " #b << " (" << _va << ")\n";               \
    }                                                                                  \
  } while (0)

struct Record
{
  int id;
  std::string name;
};
inline bool operator==(const Record &a, const Record &b)
{
  return a.id == b.id && a.name == b.name;
}
std::ostream &operator<<(std::ostream &os, const Record &r)
{
  return os << "{id:" << r.id << ",name:" << r.name << "}";
}

void test_vector_list_basic()
{
  std::cout << "\n== VectorList<int> basic ==\n";
  VectorList<int> L;
  L.push_back(1);
  L.push_back(2);
  L.push_front(0);
  EXPECT_EQ(L.size(), 3);
  EXPECT_EQ(L.at(0), 0);
  EXPECT_EQ(L.at(1), 1);
  EXPECT_EQ(L.at(2), 2);
  L.insert(1, 42);
  EXPECT_EQ(L.at(1), 42);
  L.erase(1);
  EXPECT_EQ(L.at(1), 1);
  L.swap(0, 2);
  EXPECT_EQ(L.at(0), 2);
  EXPECT_EQ(L.at(2), 0);
}

void test_linked_list_basic()
{
  std::cout << "\n== LinkedList<std::string> basic ==\n";
  LinkedList<std::string> L;
  L.push_back("b");
  L.push_front("a");
  L.push_back("c");
  EXPECT_EQ(L.size(), 3);
  EXPECT_EQ(L.at(0), std::string("a"));
  EXPECT_EQ(L.at(1), std::string("b"));
  EXPECT_EQ(L.at(2), std::string("c"));
  L.insert(1, "X");
  EXPECT_EQ(L.at(1), std::string("X"));
  L.erase(1);
  EXPECT_EQ(L.at(1), std::string("b"));
}

void test_stack()
{
  std::cout << "\n== Stack<int> on VectorList ==\n";
  Stack<int> S(std::make_unique<VectorList<int>>());
  EXPECT_TRUE(S.empty());
  S.push(10);
  S.push(20);
  S.push(30);
  EXPECT_EQ(S.size(), 3);
  EXPECT_EQ(S.top(), 30);
  S.pop();
  EXPECT_EQ(S.top(), 20);
  S.pop();
  S.pop();
  EXPECT_TRUE(S.empty());
}

void test_queue()
{
  std::cout << "\n== Queue<Record> on LinkedList ==\n";
  Queue<Record> Q(std::make_unique<LinkedList<Record>>());
  Q.enqueue({1, "a"});
  Q.enqueue({2, "b"});
  Q.enqueue({3, "c"});
  EXPECT_EQ(Q.size(), 3);
  EXPECT_EQ(Q.front(), (Record{1, "a"}));
  Q.dequeue();
  EXPECT_EQ(Q.front(), (Record{2, "b"}));
  Q.dequeue();
  Q.dequeue();
  EXPECT_TRUE(Q.empty());
}

void test_deque()
{
  std::cout << "\n== Deque<int> on LinkedList ==\n";
  Deque<int> D(std::make_unique<LinkedList<int>>()); // no RingBufferList
  D.push_front(2);
  D.push_front(1);
  D.push_back(3);
  EXPECT_EQ(D.front(), 1);
  EXPECT_EQ(D.back(), 3);
  D.pop_front();
  EXPECT_EQ(D.front(), 2);
  D.pop_back();
  EXPECT_EQ(D.back(), 2);
  D.pop_back();
  EXPECT_TRUE(D.empty());
}

void test_priqueue_min_heap()
{
  std::cout << "\n== PriQueue<int> (min-heap) on VectorList ==\n";
  PriQueue<int, std::less<int>> PQ(std::make_unique<VectorList<int>>());
  for (int x : {5, 4, 9, 1, 7, 2})
    PQ.push(x);
  EXPECT_EQ(PQ.top(), 1);
  PQ.pop();
  EXPECT_EQ(PQ.top(), 2);
  PQ.pop();
  EXPECT_EQ(PQ.top(), 4);
}

void test_priqueue_max_heap()
{
  std::cout << "\n== PriQueue<int> (max-heap) using greater<T> ==\n";
  PriQueue<int, std::greater<int>> PQ(
      std::make_unique<VectorList<int>>(), std::greater<int>{});
  for (int x : {5, 4, 9, 1, 7, 2})
    PQ.push(x);
  EXPECT_EQ(PQ.top(), 9);
  PQ.pop();
  EXPECT_EQ(PQ.top(), 7);
  PQ.pop();
  EXPECT_EQ(PQ.top(), 5);
}

int main()
{
  try
  {
    test_vector_list_basic();
    test_linked_list_basic();
    // no ring buffer tests
    test_stack();
    test_queue();
    test_deque();
    test_priqueue_min_heap();
    test_priqueue_max_heap();
  }
  catch (const std::exception &e)
  {
    std::cerr << "[UNCAUGHT EXCEPTION] " << e.what() << "\n";
    ++g_failures;
  }

  std::cout << "\n==== SUMMARY ====\n";
  if (g_failures == 0)
  {
    std::cout << "All tests passed ✅\n";
    return 0;
  }
  else
  {
    std::cout << g_failures << " test(s) failed ❌\n";
    return 1;
  }
}
