# CS F301 Assignment 2: Functional-OO Programming

**Course:** CS F301 - Principles of Programming Languages  
**Assignment:** Functional-Object-Oriented Programming  
**Date:** November 2025

---

## Overview

This project extends existing data structures (IList, LinkedList, VectorList, Stack, Queue, Deque, PriQueue) with **functional programming capabilities** using C++17 lambdas and higher-order functions.

### Key Features

- ✅ **Functional Operations**: map, filter, reduce, forEach, sort with custom comparators
- ✅ **Aggregation Methods**: reduce, count, sum, **countInversions**
- ✅ **Stream Support**: File streams, stdin (network streams), CSV parsing
- ✅ **Practical Applications**: Grade Analyzer, Stream Processing
- ✅ **Method Chaining**: Fluent API for composing operations
- ✅ **Type Safety**: Template-based generic programming

---

## Quick Start

### Build Everything (Single Command)
```bash
chmod +x build.sh
./build.sh
```

### Run Tests
```bash
./build/test_functional    # 16 functional operation tests
./build/test_all          # Original data structure tests
```

### Run Applications
```bash
./build/demo                             # Comprehensive demonstrations
./build/stream_demo                      # Stream & network processing
./build/grade_analyzer data/students.csv # Grade analysis
```

---

## Architecture

### Design Principle: Composition over Modification

```
┌─────────────────────────────────────────┐
│   Application Layer                     │
│   - Grade Analyzer                      │
│   - Stream Processing                   │
└─────────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────────┐
│   Functional API (FunctionalList<T>)    │
│   - map, filter, reduce                 │
│   - sort with custom comparators        │
│   - countInversions, aggregations       │
└─────────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────────┐
│   Stream I/O (StreamReader)             │
│   - File streams, stdin, CSV parsing    │
└─────────────────────────────────────────┘
                  ↓
┌─────────────────────────────────────────┐
│   Data Structures (Unchanged)           │
│   - IList, LinkedList, VectorList       │
└─────────────────────────────────────────┘
```

**Key Design Decision:** FunctionalList *wraps* IList without modifying existing code (Open-Closed Principle).

---

---

## FunctionalList<T> API Reference

### Transformation Operations

| Operation | Signature | Description |
|-----------|-----------|-------------|
| `map<R>()` | `map<R>(function<R(const T&)>)` | Transform elements from T to R |
| `filter()` | `filter(function<bool(const T&)>)` | Select elements matching predicate |
| `reduce<R>()` | `reduce<R>(R init, F fn)` | Aggregate to single value |

### Sorting and Queries

| Operation | Signature | Description |
|-----------|-----------|-------------|
| `sort()` | `sort(function<bool(const T&, const T&)>)` | Sort with custom comparator |
| `find()` | `find(function<bool(const T&)>)` | Find first matching element |
| `count()` | `count(function<bool(const T&)>)` | Count matching elements |
| `any()` | `any(function<bool(const T&)>)` | Check if any match |
| `all()` | `all(function<bool(const T&)>)` | Check if all match |

### Aggregation Methods

| Operation | Signature | Description |
|-----------|-----------|-------------|
| `countInversions()` | `int countInversions()` | Count pairs (i,j) where i<j but arr[i]>arr[j] |
| `sum()` | `T sum()` | Sum all elements |
| `forEach()` | `forEach(function<void(const T&)>)` | Apply side-effect to each |

### Utility Operations

| Operation | Description |
|-----------|-------------|
| `take(n)` | Get first n elements |
| `skip(n)` | Skip first n elements |
| `reverse()` | Reverse order |
| `distinct()` | Remove duplicates |

---

## Example Usage

### Basic Functional Operations
```cpp
using namespace std;

FunctionalList<int> nums = FunctionalList<int>::from({1, 2, 3, 4, 5});

// Map: double all numbers
auto doubled = nums.map<int>([](const int& x) { return x * 2; });

// Filter: get even numbers
auto evens = nums.filter([](const int& x) { return x % 2 == 0; });

// Reduce: sum all
int sum = nums.reduce(0, [](int acc, const int& x) { return acc + x; });
```

### Method Chaining
```cpp
auto result = nums
    .filter([](const int& x) { return x > 0; })
    .map<int>([](const int& x) { return x * x; })
    .filter([](const int& x) { return x < 100; });
```

### Custom Sorting
```cpp
// Descending order
nums.sort([](const int& a, const int& b) { return a > b; });

// Sort students by average
students.sort([](const Student& a, const Student& b) { 
    return a.average > b.average; 
});
```

### Counting Inversions
```cpp
FunctionalList<int> arr = FunctionalList<int>::from({3, 1, 4, 1, 5, 9, 2, 6});
int inversions = arr.countInversions();  // Returns 8
// Inversion = pair (i,j) where i<j but arr[i]>arr[j]
```

### Stream Processing
```cpp
// Read from file
auto lines = StreamReader::readLinesFromFile("data.txt");

// Read from stdin (network stream, pipe)
auto input = StreamReader::readLinesFromStdin();

// Read CSV
auto rows = StreamReader::readCSV("data.csv");

// Read numbers
auto numbers = StreamReader::readNumbersFromFile<int>("numbers.txt");
```

---

## Applications

### 1. Grade Analyzer
**File:** `examples/grade_analyzer.cpp`

Features:
- CSV file parsing for student records
- Automatic grade computation (A-F)
- Statistical analysis (average, min, max, distribution)
- Multiple sorting options (by average, by name)
- Filtering (passing students, by grade, by threshold)
- Interactive menu with 9 options

**Functional operations used:**
- `filter()` - select passing students, filter by grade
- `sort()` - sort by average or name with custom comparators
- `reduce()` - compute class statistics
- `count()` - grade distribution
- `forEach()` - display and output

### 2. Stream Processing Demo
**File:** `examples/stream_demo.cpp`

Demonstrates:
- File stream reading
- Network stream simulation
- CSV parsing
- Number stream processing
- Inversion counting
- Functional transformations on streams

---

## Design Decisions

### 1. Composition Pattern
**Decision:** FunctionalList wraps IList, doesn't modify it

**Rationale:**
- ✅ Preserves existing, tested code
- ✅ Follows Open-Closed Principle
- ✅ Easy to test independently
- ✅ No breaking changes

### 2. Lambda Parameters
**Decision:** Use `function<>` types for lambda parameters

**Rationale:**
- ✅ Standard library type
- ✅ Clear function signature
- ✅ Works with all callables
- ✅ Better error messages

### 3. In-Place Sort
**Decision:** `sort()` modifies list instead of returning copy

**Rationale:**
- ✅ Memory efficient (O(1) space vs O(n))
- ✅ Matches std::sort behavior
- ✅ Performance: no copying overhead

### 4. Count Inversions - O(n²) Algorithm
**Decision:** Simple nested loop for inversions

**Rationale:**
- ✅ Clear, readable implementation
- ✅ Sufficient for educational purposes
- ✅ Easy to verify correctness
- Note: O(n log n) merge-sort variant exists for production

---

## Testing

### Test Suite
**File:** `tests/test_functional.cpp`

**Coverage:** 16 comprehensive tests
- ✅ map with type transformation
- ✅ filter with predicates  
- ✅ reduce (sum, product)
- ✅ sort (ascending, descending, custom)
- ✅ Method chaining
- ✅ count, find, any, all
- ✅ take, skip, reverse, distinct
- ✅ String operations
- ✅ Custom struct operations

**Result:** All tests pass ✓

---

## File Structure

```
Assignment2/
├── src/
│   ├── FunctionalList.hpp     ⭐ Functional API
│   ├── StreamReader.hpp       ⭐ Stream I/O
│   ├── IList.hpp              (unchanged)
│   ├── LinkedList.hpp         (unchanged)
│   ├── VectorList.hpp         (unchanged)
│   └── Stack.hpp, Queue.hpp... (unchanged)
│
├── examples/
│   ├── grade_analyzer.cpp     ⭐ Grade analysis app
│   ├── demo.cpp               ⭐ Comprehensive demos
│   └── stream_demo.cpp        ⭐ Stream processing
│
├── tests/
│   ├── test_functional.cpp    ⭐ Functional tests
│   └── test_all.cpp           (unchanged)
│
├── data/
│   └── students.csv           Sample data
│
├── build.sh                   ⭐ Build script
├── README.md                  This file
└── DELIVERABLES.md            Development documentation
```

---

## Requirements Fulfilled

| Requirement | Implementation | File |
|-------------|----------------|------|
| Functional operations | map, filter, reduce | FunctionalList.hpp |
| Custom comparators | sort() with lambdas | FunctionalList.hpp |
| File reading | StreamReader | StreamReader.hpp |
| Network streams | stdin, simulation | StreamReader.hpp |
| Aggregations | reduce, count, sum, countInversions | FunctionalList.hpp |
| Mapping transformations | map<R>() | FunctionalList.hpp |
| Practical application | Grade Analyzer | grade_analyzer.cpp |
| Stream processing | Stream demo | stream_demo.cpp |

---

## Performance Notes

### Time Complexity
- `map()`, `filter()`, `forEach()`: O(n)
- `reduce()`, `count()`, `sum()`: O(n)
- `sort()`: O(n log n) average (quicksort)
- `countInversions()`: O(n²)
- `find()`: O(n) worst, early termination
- `distinct()`: O(n²) (naive implementation)

### Space Complexity
- Most operations: O(n) for new list
- `sort()`: O(log n) recursion stack
- `reduce()`: O(1)

---

## What is Functional-OO?

**Functional Programming:**
- Focus on WHAT to compute (declarative)
- Use higher-order functions (functions as parameters)
- Prefer immutability (return new data)
- Lambdas specify transformations

**Object-Oriented Programming:**
- Encapsulation (data + methods)
- Interfaces and abstraction (IList)
- Composition and inheritance
- Implementation details hidden

**Functional-OO Combination:**
- **OO structure** for data organization (classes, interfaces)
- **Functional operations** for data transformation (map, filter, reduce)
- **Lambdas** let users specify WHAT
- **Library** handles HOW (iteration, memory management)

### Example:
```cpp
// User specifies WHAT (lambda):
students.filter([](const Student& s) { return s.average >= 60; })

// Library handles HOW:
// - Iterate through IList
// - Evaluate predicate
// - Collect results
// - Memory management
```

---

## Future Enhancements

Potential additions:
- `flatMap()` - map and flatten nested lists
- `groupBy()` - group elements by key
- `zip()` - combine two lists
- `partition()` - split by predicate
- Lazy evaluation with iterators
- Parallel processing variants
- O(n log n) merge-sort based inversion counting

---

## References

- C++17 Standard: Lambda expressions, templates
- Design Patterns: Wrapper, Strategy, Fluent Interface
- Functional Programming Principles
- Assignment Specification: Prof. Ramprasad S Joshi

---

**End of Documentation**
