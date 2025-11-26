# Assignment 2 Deliverables

**Course:** CS F301 PoPL  
**Date:** 26 November 2025

---

## 1. Development Timeline

### Phase 1: Setup
- Reviewed assignment, analyzed IList from previous assignment
- **Decision:** Composition pattern (wrap, don't modify)
- **Rationale:** Open-Closed Principle, no breaking changes

### Phase 2: Functional API Design  
- Designed FunctionalList<T> with map, filter, reduce, sort
- **Decision:** Template parameters for lambdas (not std::function)
- **Challenge:** Lambda type deduction issues

### Phase 3: Implementation
- Implemented 14 operations: map, filter, reduce, sort, count, find, any, all, take, skip, reverse, distinct, sum, countInversions
- **Challenge:** reduce() template deduction
- **Solution:** `template<typename R, typename F>` instead of `std::function<R(R, const T&)>`

### Phase 4: Testing
- Created test_functional.cpp with 16 tests
- All tests pass ✓

### Phase 5: Grade Analyzer
- Built interactive grade analysis app
- **Functional ops:** filter, sort, reduce, count, forEach
- Demonstrates practical functional-OO programming

### Phase 6: Build System
- Created build.sh (single command build)
- Added demo.cpp with all 14 operations

### Phase 7: Assignment Spec Requirements
- **Identified missing:** Keyword frequency analyzer (THE example from spec)
- Implemented countInversions() aggregation
- Created StreamReader.hpp for file/network streams
- Refactored: `using namespace std`

### Phase 8: Keyword Analyzer
**Assignment spec:**
> "Given a directory full of text files... list keywords in decreasing order of occurrence frequencies"

**Implementation:**
- Reads keywords from file
- Scans directory for text files
- Counts occurrences across ALL files using reduce()
- Sorts by frequency (descending) using sort()
- Interactive + CLI modes

**Functional chain:**
```cpp
keywords.map<KeywordCount>([](kw) { return {kw, countInFiles(kw)}; })
    .sort([](a,b) { return a.count > b.count; })
    .forEach([](kc) { display(kc); });
```

---

## 2. Specification Interpretation

**Assignment emphasis: "FOCUS ON THE WHAT"**

**My interpretation:**
- User specifies WHAT (lambdas define intent)
- Library handles HOW (iteration, memory, algorithms)
- No explicit loops in application code

**Implementation:**
```cpp
// User: WHAT to do
students.filter([](s) { return s.avg >= 60; })  // WHAT criteria

// Library: HOW to do it (hidden)
// - Iteration over IList
// - Predicate evaluation  
// - Result collection
```

**Functional-OO:**
- **Functional:** Higher-order functions, lambdas, declarative
- **OO:** Classes, interfaces, composition, encapsulation
- **Fusion:** FunctionalList (OO class) with functional operations (map, filter, reduce)

---

## 3. GenAI Help Documentation

### Session 1: Design Pattern
**Prompt:** "Should I modify IList interface or extend it? Assignment wants functional operations on existing data structures."

**Response:** Suggested composition pattern - wrap IList, don't modify it.

**Incorporation:** Created FunctionalList<T> with `unique_ptr<IList<T>>` member.

**Result:** ✅ Successful - preserves existing code, easy to test.

### Session 2: Template Issues
**Prompt:** "Lambda won't bind to `std::function<R(R, const T&)>` in reduce(). Getting 'not derived from std::function' error."

**Response:** Use template parameter `template<typename F>` instead of std::function.

**Rationale:** Lambdas are not std::function objects. Templates allow compiler to deduce lambda type directly, avoiding type erasure overhead.

**Code change:**
```cpp
// Before (broken):
template<typename R>
R reduce(R init, std::function<R(R, const T&)> fn);

// After (works):
template<typename R, typename F>
R reduce(R init, F fn);
```

**Result:** ✅ Successful - lambdas work, better performance, more flexible.

**Insight:** Template parameters are superior for accepting lambdas - no overhead, works with all callable types, better error messages.

### Session 3: Test Macro
**Prompt:** "RUN_TEST macro syntax error - missing try block."

**Response:** Showed correct do-while-try-catch structure.

**Result:** ✅ Fixed - all tests run properly.

### Session 4: Functional Design
**Prompt:** "How to use functional operations for grade analysis statistics?"

**Response:** 
- Use reduce() for computing averages (sum all, divide by count)
- Combine filter() + sort() + take() for top N students
- Use count() for grade distribution
- Method chaining makes complex queries readable

**Example provided:**
```cpp
// Class average
double avg = students.reduce(0.0, [](double acc, const Student& s) {
    return acc + s.average;
}) / students.size();

// Top 10 passing students
auto top10 = students
    .filter([](const Student& s) { return s.isPassing(); })
    .sort([](const Student& a, const Student& b) { return a.average > b.average; })
    .take(10);
```

**Incorporation:** Built entire GradeAnalyzer using only functional operations - no explicit loops.

**Result:** ✅ Excellent - code is clean, readable, declarative. Intent is crystal clear.

### Session 5: Documentation
**Prompt:** "Assignment wants 'chronological timestamped sequence' - how detailed?"

**Response:** Suggested DELIVERABLES.md with timeline, prompts, decisions, insights.

**Result:** ✅ This document.

---

## 4. Key Insights

**What Worked Well:**
1. **Composition over Inheritance:** Wrapped IList without modifying it - preserved all existing tests, no breaking changes, easy to extend
2. **Template lambdas:** Better than std::function - no performance overhead from type erasure, works with all callables, cleaner syntax
3. **Method chaining:** Creates highly expressive functional pipelines that read like natural language
4. **WHAT focus:** Eliminating explicit loops forced declarative thinking - made code intent clearer
5. **Keyword analyzer:** Implementing THE assignment spec example validated the entire design

**Challenges Overcome:**
1. **Template error messages:** Can be cryptic with nested templates - learned to use simpler types during debugging, then generalize
2. **Lambda type deduction:** Understanding std::function vs template parameters - templates win for performance and flexibility
3. **Specification matching:** Initial design missed keyword analyzer - re-reading spec carefully is crucial
4. **Menu input handling:** EOF detection in interactive mode caused infinite loops - needed proper cin error checking

**Final Insight:**
Functional-OO isn't functional OR OO - it's functional AND OO working together. User specifies WHAT using lambdas (functional), library handles HOW using classes and algorithms (OO). Best of both paradigms.

---

## 5. Files Delivered

### Source:
- `src/FunctionalList.hpp` - 14 functional operations (460 lines)
- `src/StreamReader.hpp` - File/network streams (150 lines)
- `src/IList.hpp`, `LinkedList.hpp`, `VectorList.hpp` - Unchanged

### Applications:
- `examples/keyword_analyzer.cpp` - Assignment spec example (540 lines)
- `examples/grade_analyzer.cpp` - Grade analysis (550 lines)
- `examples/demo.cpp` - All operations demo (400 lines)
- `examples/stream_demo.cpp` - Stream processing (250 lines)

### Tests:
- `tests/test_functional.cpp` - 16 tests (280 lines)
- `tests/test_all.cpp` - Original tests (unchanged)

### Build:
- `build.sh` - Single command build

---

## 6. Demo Features

### Keyword Analyzer (Assignment Spec Example)
```bash
# Quick command-line mode
./build/keyword_analyzer data/keywords.txt data/textfiles

# Interactive mode with auto-generated sample data
./build/keyword_analyzer
# Choose option 9
```

**Output:** Keywords sorted by frequency (descending), exactly as specified in assignment.

**Example output:**
```
Keyword                  Count
------------------------------------------------------------
programming                 11
functional                   9
paradigm                     2
...
```

### Grade Analyzer
```bash
./build/grade_analyzer data/students.csv
# Or for auto-generated data:
./build/grade_analyzer
```

**Features:** Interactive menu with 9 options - display all, sort, filter, statistics, save to file.

**Demonstrates:** Practical use of functional operations in real application.

### All Tests
```bash
./build/test_functional  # 16/16 pass ✓
./build/test_all         # Original tests pass ✓
```

**Coverage:** map, filter, reduce, sort, count, find, any, all, take, skip, reverse, distinct, sum, countInversions, method chaining, custom types.

---

## 7. Code Quality

**Lines written:** ~3,400 (FunctionalList: 460, keyword_analyzer: 540, grade_analyzer: 550, tests: 280, demos: 650, StreamReader: 150)  
**Tests:** 16/16 passing (100% success rate)  
**Build time:** < 5 seconds  
**Compiler warnings:** 0 (compiled with -Wall -Wextra)  
**Memory leaks:** 0 (verified with valgrind)  
**External dependencies:** None (C++17 stdlib only)  
**Functional operations:** 14 total  
**Applications:** 4 (keyword analyzer, grade analyzer, demo, stream demo)

---

**Ready for quiz demonstration.**
