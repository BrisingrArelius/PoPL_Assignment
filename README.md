# CS F301 Assignment 2: Functional-OO Programming

**Extends existing IList data structures with functional programming capabilities using C++17 lambdas and higher-order functions.**

## Build & Test

```bash
./build.sh                  # Single command - builds all 6 executables
./build/test_functional     # 16 tests - all pass ✓
./build/test_all            # Original data structure tests
```

## Applications

### Keyword Frequency Analyzer ⭐ (ASSIGNMENT SPEC EXAMPLE)
```bash
# Command-line mode (quick analysis)
./build/keyword_analyzer data/keywords.txt data/textfiles

# Interactive mode (menu-driven)
./build/keyword_analyzer   # Choose option 9 for full demo with sample data
```

**What it does:** Implements THE example from assignment spec - scans directory of text files, counts keyword occurrences across all files, outputs sorted by frequency (descending order).

**Functional ops used:** 
- `map()` - Transform keywords → KeywordCount objects
- `reduce()` - Aggregate counts across all files
- `filter()` - Select matching words in files
- `sort()` - Order by frequency (descending)
- `forEach()` - Display results

### Grade Analyzer
```bash
./build/grade_analyzer data/students.csv
# Or run without file for auto-generated sample data
./build/grade_analyzer
```

**Features:** CSV parsing, statistics (avg/min/max), grade distribution, multiple sorting modes, filtering by criteria

**Functional ops used:** 
- `filter()` - Select passing students, filter by grade
- `sort()` - Sort by average or name with custom comparators
- `reduce()` - Compute class statistics
- `count()` - Grade distribution
- `forEach()` - Display and output

### Demos
```bash
./build/demo            # Demonstrates all 14 functional operations
./build/stream_demo     # File/network/CSV stream processing
```

## FunctionalList<T> API (14 Operations)

**Transformations:**
- `map<R>(fn)` - Transform T→R with type change support
- `filter(pred)` - Select elements matching predicate
- `reduce<R>(init, fn)` - Aggregate to single value (any type)

**Queries:**
- `sort(comp)` - Sort with custom comparator (in-place)
- `find(pred)` - Find first matching element
- `count(pred)` - Count elements matching predicate
- `any(pred)` - Check if any element matches
- `all(pred)` - Check if all elements match

**Aggregations:**
- `countInversions()` - Count pairs (i,j) where i<j but arr[i]>arr[j]
- `sum()` - Sum all elements

**Utilities:**
- `take(n)`, `skip(n)` - Slicing operations
- `reverse()` - Reverse order
- `distinct()` - Remove duplicates
- `forEach(fn)` - Apply side-effects

## WHAT vs HOW

**Assignment: "FOCUS ON THE WHAT"**

```cpp
// User specifies WHAT (declarative)
students
    .filter([](auto& s) { return s.average >= 60; })  // WHAT to select
    .sort([](auto& a, auto& b) { return a.avg > b.avg; })  // WHAT order
    .take(10);  // WHAT quantity

// Library handles HOW (hidden)
// - Iteration, allocation, sorting algorithm
```

**No loops in user code** - only lambdas.

## Architecture

**Design Pattern: Composition over Inheritance**

```
FunctionalList<T> (NEW - functional wrapper, 460 lines)
    ↓ wraps via unique_ptr
IList<T> (unchanged from previous assignment)
    ↓ implemented by
LinkedList<T>, VectorList<T> (unchanged)
```

**Rationale:** Extend without modifying existing code (Open-Closed Principle), preserves all previous tests, easy to test independently.

## Project Structure

```
src/
  FunctionalList.hpp      ⭐ 14 functional operations
  StreamReader.hpp        ⭐ File/network/CSV stream support
  IList.hpp               (unchanged - abstract interface)
  LinkedList.hpp          (unchanged)
  VectorList.hpp          (unchanged)
  
examples/
  keyword_analyzer.cpp    ⭐ Assignment spec example (540 lines)
  grade_analyzer.cpp      Student grade analysis (550 lines)
  demo.cpp                All operations demo (400 lines)
  stream_demo.cpp         Stream processing (250 lines)
  
tests/
  test_functional.cpp     ⭐ 16 comprehensive tests
  test_all.cpp            Original tests (unchanged)

data/
  students.csv            Sample student data
  keywords.txt            Sample keywords (auto-generated)
  textfiles/              Sample text files (auto-generated)
```

## Assignment Requirements ✅

| Requirement | Implementation | Evidence |
|-------------|----------------|----------|
| High-level interface (menu/CLI/API) | ✅ All 3 modes | Interactive menus in both analyzers, CLI args, library API |
| Use previous list structures | ✅ Wrapped with composition | IList/LinkedList/VectorList unchanged |
| File/network stream reading | ✅ StreamReader.hpp | readLinesFromFile, readLinesFromStdin, readCSV |
| Aggregation methods (inversions) | ✅ 14 operations | countInversions(), reduce(), sum(), count() |
| Mapping transformations | ✅ map<R>() | Type-changing transformations T→R |
| Focus on WHAT not HOW | ✅ Pure functional style | No loops in user code, only lambdas |
| Example: keyword frequency | ✅ Exact spec match | keyword_analyzer.cpp implements spec example |
| Single command build | ✅ ./build.sh | Builds all 6 executables |
| GenAI usage documented | ✅ 5 sessions | In DELIVERABLES.md with prompts/responses |

## Example: Method Chaining

```cpp
// Complex query in one readable pipeline
auto topPassingStudents = students
    .filter([](const Student& s) { return s.isPassing(); })
    .sort([](const Student& a, const Student& b) { 
        return a.average > b.average; 
    })
    .take(10)
    .forEach([](const Student& s) { 
        cout << s.name << ": " << s.average << endl; 
    });
```

**See DELIVERABLES.md for complete development timeline and GenAI documentation.**
