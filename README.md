# CS F301 Assignment 2: Functional-OO Programming

**Author:** Assignment 2 Team  
**Date:** November 2025  
**Course:** CS F301 - Principles of Programming Languages

## Table of Contents
1. [Overview](#overview)
2. [Design Philosophy](#design-philosophy)
3. [Architecture](#architecture)
4. [Implementation Details](#implementation-details)
5. [Build and Run](#build-and-run)
6. [Use Cases](#use-cases)
7. [Design Decisions](#design-decisions)
8. [Future Enhancements](#future-enhancements)

---

## Overview

This assignment extends the previous data structures assignment (IList, LinkedList, VectorList, Stack, Queue, etc.) with **functional programming** capabilities. The goal is to demonstrate **Functional-Object-Oriented (Functional-OO)** programming paradigm using C++17 lambdas and higher-order functions.

### Key Features

- **Functional Operations**: map, filter, reduce, forEach
- **Flexible Sorting**: Custom comparators using lambdas
- **Method Chaining**: Fluent API for composing operations
- **Type Safety**: Template-based generic programming
- **Practical Application**: Grade Analyzer as primary use case

---

## Design Philosophy

### What is Functional-OO?

The assignment follows these principles:

1. **Focus on WHAT, not HOW**
   - Users specify transformations using lambdas
   - Library handles iteration and implementation details

2. **Composition over Modification**
   - Existing IList interface remains unchanged
   - FunctionalList wraps existing implementations
   - Follows Open-Closed Principle

3. **Higher-Order Functions**
   - Functions that take functions as parameters
   - Enable declarative programming style

4. **Immutability Preference**
   - Operations return new lists (except sort which is in-place)
   - Original data preserved when possible

### Example: Functional vs Procedural

**Procedural Style:**
```cpp
std::vector<int> evens;
for (int i = 0; i < list.size(); ++i) {
    if (list[i] % 2 == 0) {
        evens.push_back(list[i] * 2);
    }
}
```

**Functional Style:**
```cpp
auto result = list
    .filter([](int x) { return x % 2 == 0; })
    .map<int>([](int x) { return x * 2; });
```

---

## Architecture

### Layer Structure

```
┌─────────────────────────────────────────┐
│   Application Layer                     │
│   - Grade Analyzer (examples/)          │
│   - Interactive menu system             │
└─────────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────────┐
│   Functional API Layer                  │
│   - FunctionalList<T>                   │
│   - map, filter, reduce, sort, etc.     │
└─────────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────────┐
│   Data Structure Layer                  │
│   - IList<T> interface                  │
│   - LinkedList<T>, VectorList<T>        │
│   - Stack, Queue, Deque, PriQueue       │
└─────────────────────────────────────────┘
```

### File Structure

```
Assignment2/
├── src/
│   ├── IList.hpp              # Abstract list interface
│   ├── LinkedList.hpp         # Doubly-linked list implementation
│   ├── VectorList.hpp         # Vector-based list implementation
│   ├── Stack.hpp              # Stack adapter
│   ├── Queue.hpp              # Queue adapter
│   ├── Deque.hpp              # Double-ended queue
│   ├── PriQueue.hpp           # Priority queue
│   └── FunctionalList.hpp     # ⭐ NEW: Functional wrapper
│
├── examples/
│   └── grade_analyzer.cpp     # ⭐ Grade analyzer application
│
├── tests/
│   ├── test_all.cpp           # Original data structure tests
│   └── test_functional.cpp    # ⭐ NEW: Functional operations tests
│
├── data/
│   └── students.csv           # ⭐ Sample student data
│
├── build.sh                   # ⭐ Build script
└── README.md                  # ⭐ This file
```

---

## Implementation Details

### FunctionalList<T> API

#### Core Operations

| Operation | Signature | Description | Example |
|-----------|-----------|-------------|---------|
| **map** | `map<R>(fn: T→R)` | Transform elements | `.map<int>([](double x) { return (int)x; })` |
| **filter** | `filter(pred: T→bool)` | Select elements | `.filter([](int x) { return x > 0; })` |
| **reduce** | `reduce<R>(init: R, fn: (R,T)→R)` | Aggregate | `.reduce(0, [](int acc, int x) { return acc + x; })` |
| **forEach** | `forEach(fn: T→void)` | Side-effects | `.forEach([](int x) { cout << x; })` |

#### Sorting and Searching

| Operation | Signature | Description | Example |
|-----------|-----------|-------------|---------|
| **sort** | `sort(comp: (T,T)→bool)` | Custom sort | `.sort([](int a, int b) { return a > b; })` |
| **find** | `find(pred: T→bool)` | Find first match | `.find([](int x) { return x > 10; })` |
| **count** | `count(pred: T→bool)` | Count matches | `.count([](int x) { return x % 2 == 0; })` |
| **any** | `any(pred: T→bool)` | Check existence | `.any([](int x) { return x < 0; })` |
| **all** | `all(pred: T→bool)` | Check all | `.all([](int x) { return x >= 0; })` |

#### Utility Operations

| Operation | Signature | Description | Example |
|-----------|-----------|-------------|---------|
| **take** | `take(n: int)` | First n elements | `.take(5)` |
| **skip** | `skip(n: int)` | Skip n elements | `.skip(3)` |
| **reverse** | `reverse()` | Reverse order | `.reverse()` |
| **distinct** | `distinct()` | Remove duplicates | `.distinct()` |
| **sum** | `sum()` | Sum all elements | `.sum()` |

### Design Patterns Used

1. **Wrapper (Adapter) Pattern**
   - FunctionalList wraps IList implementations
   - Adds functionality without modifying existing code

2. **Strategy Pattern**
   - Lambdas as interchangeable algorithms
   - Custom comparators for sorting

3. **Template Method Pattern**
   - Higher-order functions define algorithm structure
   - Lambdas fill in specific steps

4. **Fluent Interface**
   - Method chaining for readable code
   - Each operation returns FunctionalList

---

## Build and Run

### Prerequisites

- C++17 compatible compiler (g++ 7.0+ or clang++ 5.0+)
- Linux/Unix environment (tested on Ubuntu)

### Single Command Build

```bash
chmod +x build.sh
./build.sh
```

### Run Tests

```bash
# Test functional operations
./build/test_functional

# Test original data structures
./build/test_all
```

### Run Grade Analyzer

```bash
# With sample data
./build/grade_analyzer data/students.csv

# With generated sample data (no file needed)
./build/grade_analyzer
```

### Manual Build (if needed)

```bash
# Compile functional tests
g++ -std=c++17 -Wall -Wextra -O2 tests/test_functional.cpp -o build/test_functional

# Compile grade analyzer
g++ -std=c++17 -Wall -Wextra -O2 examples/grade_analyzer.cpp -o build/grade_analyzer
```

---

## Use Cases

### 1. Grade Analyzer (Primary Use Case)

**Problem:** Process student grades, compute statistics, generate reports

**Functional Operations Used:**
- `map`: Compute averages from score lists
- `filter`: Select passing students, filter by grade
- `reduce`: Calculate class average, find min/max
- `sort`: Sort by average (descending) or name (alphabetically)
- `count`: Count students per grade category
- `forEach`: Display students, save to file

**Example Workflow:**
```cpp
// Load students from CSV
analyzer.loadFromCSV("students.csv");

// Get top 5 students (functional: sort + take)
auto top5 = students
    .sort([](const Student& a, const Student& b) {
        return a.average > b.average;
    })
    .take(5);

// Get passing students with grade A (functional: filter chaining)
auto topPassers = students
    .filter([](const Student& s) { return s.isPassing(); })
    .filter([](const Student& s) { return s.grade == 'A'; });

// Compute class statistics (functional: reduce)
double classAvg = students.reduce(0.0, [](double acc, const Student& s) {
    return acc + s.average;
}) / students.size();
```

**Features:**
- Interactive menu system
- Load from CSV or generate sample data
- Multiple sorting options
- Statistical analysis
- Export results

---

## Design Decisions

### 1. Why Composition over Inheritance?

**Decision:** FunctionalList wraps IList instead of extending it

**Rationale:**
- ✅ **Preserves existing code**: IList interface unchanged
- ✅ **Flexibility**: Can wrap any IList implementation
- ✅ **Testability**: Easy to test separately
- ✅ **Open-Closed Principle**: Open for extension, closed for modification

**Alternative Considered:** Extend IList with functional methods
- ❌ Would require modifying stable interface
- ❌ Would force all implementations to change
- ❌ Violates separation of concerns

### 2. Why Template-Based Reduce?

**Decision:** `template<typename R, typename F> R reduce(R init, F fn)`

**Rationale:**
- ✅ **Flexibility**: Accepts any callable (lambda, function pointer, functor)
- ✅ **Performance**: No std::function overhead
- ✅ **Type deduction**: Compiler infers types automatically

**Alternative Considered:** `std::function<R(R, const T&)>`
- ❌ Performance overhead from type erasure
- ❌ Doesn't accept all lambda types without explicit conversion

### 3. Why In-Place Sort?

**Decision:** `sort()` modifies the list instead of returning new one

**Rationale:**
- ✅ **Efficiency**: Avoids copying entire list
- ✅ **Practical**: Matches std::sort behavior
- ✅ **Memory**: O(1) space instead of O(n)

**Alternative Considered:** Return sorted copy
- ❌ O(n) memory overhead
- ❌ Performance penalty for large lists

### 4. Why QuickSort?

**Decision:** Implement quicksort for custom comparator support

**Rationale:**
- ✅ **O(n log n) average case**: Good performance
- ✅ **In-place**: Minimal memory overhead
- ✅ **Custom comparators**: Easy to pass lambda

**Alternative Considered:** Merge sort
- ❌ O(n) extra space needed
- ✅ Stable (but not required here)

### 5. Why VectorList as Default Backend?

**Decision:** FunctionalList uses VectorList by default

**Rationale:**
- ✅ **Cache locality**: Better performance for iteration
- ✅ **Random access**: O(1) for at() operations
- ✅ **Simplicity**: Easier to reason about

**Alternative Considered:** LinkedList
- ❌ Poor cache performance
- ❌ O(n) random access
- ✅ Better for insertions (but functional ops don't need this)

---

## Testing Strategy

### Unit Tests (test_functional.cpp)

16 comprehensive tests covering:
- ✅ map with type transformation
- ✅ filter with predicates
- ✅ reduce for aggregation
- ✅ sort (ascending & descending)
- ✅ Method chaining
- ✅ count, find, any, all
- ✅ take, skip, reverse
- ✅ distinct, sum
- ✅ String operations
- ✅ Custom struct operations

**All tests pass ✓**

### Integration Test (grade_analyzer.cpp)

Real-world application demonstrating:
- File I/O with CSV parsing
- Complex data transformations
- Multiple functional operations composed
- Interactive user interface
- Statistical computations

---

## Performance Considerations

### Time Complexity

| Operation | Complexity | Notes |
|-----------|-----------|--------|
| map | O(n) | Linear scan |
| filter | O(n) | Linear scan |
| reduce | O(n) | Linear scan |
| sort | O(n log n) | Quicksort average case |
| find | O(n) worst | Early termination on match |
| count | O(n) | Full scan needed |
| distinct | O(n²) | Naive implementation |

### Space Complexity

| Operation | Complexity | Notes |
|-----------|-----------|--------|
| map | O(n) | New list created |
| filter | O(n) worst | New list (may be smaller) |
| reduce | O(1) | Single accumulator |
| sort | O(log n) | Quicksort recursion stack |

### Optimization Opportunities

1. **distinct()**: Use hash set for O(n) instead of O(n²)
2. **Lazy evaluation**: Implement iterators for chained operations
3. **Parallel processing**: Add parallel map/reduce variants
4. **Move semantics**: Optimize returns with std::move

---

## Future Enhancements

### Additional Functional Operations

```cpp
// Potential additions:
- flatMap: Map and flatten nested lists
- groupBy: Group elements by key
- partition: Split into two lists based on predicate
- zip: Combine two lists element-wise
- scan: Cumulative reduce (returns intermediate results)
```

### Other Use Cases to Implement

1. **Keyword Frequency Counter** (from assignment spec)
   - Read multiple text files
   - Count keyword occurrences
   - Sort by frequency

2. **File Statistics Analyzer**
   - Process multiple files
   - Compute word count, line count
   - Filter by size/type

3. **Data Transformation Pipeline**
   - Read CSV with numbers
   - Clean outliers
   - Transform and aggregate

### Performance Improvements

- Move to std::span for views (C++20)
- Add parallel algorithms (C++17 execution policies)
- Implement lazy evaluation with ranges (C++20)

---

## Lessons Learned

### What Worked Well

1. **Composition Pattern**: Made extension easy without breaking existing code
2. **Lambda Syntax**: C++17 lambdas are expressive and type-safe
3. **Template Metaprogramming**: Enabled generic, reusable code
4. **Test-Driven Development**: Caught bugs early

### Challenges Faced

1. **Template Error Messages**: Can be cryptic
   - Solution: Use simpler types during debugging

2. **Lambda Type Deduction**: std::function vs templates
   - Solution: Use template parameters for lambdas

3. **Method Chaining**: Return type management
   - Solution: Consistent return of FunctionalList<T>

### Key Insights

1. **Functional ≠ Pure Functional**: C++ allows hybrid approach
2. **WHAT vs HOW**: Lambdas truly shift focus to specification
3. **Abstraction Layers**: Well-designed layers make extension trivial
4. **Performance Tradeoffs**: Functional style can have overhead, but readability often wins

---

## Conclusion

This assignment successfully demonstrates **Functional-Object-Oriented Programming** in C++ by:

1. ✅ Extending existing OO design with functional capabilities
2. ✅ Using lambdas and higher-order functions extensively
3. ✅ Implementing practical use case (Grade Analyzer)
4. ✅ Maintaining clean architecture and separation of concerns
5. ✅ Providing comprehensive testing and documentation

The result is a flexible, expressive library that combines the best of both paradigms:
- **OO**: Encapsulation, interfaces, composition
- **Functional**: Declarative transformations, immutability preference, higher-order functions

---

## References

- C++17 Standard: Lambda expressions
- Design Patterns: Gang of Four
- Functional Programming Principles
- Assignment Specification: Prof. Ramprasad S Joshi

---

**End of Documentation**
