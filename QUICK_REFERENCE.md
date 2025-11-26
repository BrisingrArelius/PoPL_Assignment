# FunctionalList<T> Quick Reference Guide

## Creating a FunctionalList

```cpp
// From initializer list
FunctionalList<int> nums = FunctionalList<int>::from({1, 2, 3, 4, 5});

// From vector
std::vector<std::string> words = {"hello", "world"};
FunctionalList<std::string> list = FunctionalList<std::string>::from(words);

// Empty list
FunctionalList<double> empty;
```

## Basic Operations

```cpp
list.push_back(10);        // Add to end
list.push_front(0);        // Add to front
list.at(2);                // Access element at index 2
list.size();               // Get size
list.empty();              // Check if empty
list.clear();              // Remove all elements
```

## Functional Operations

### map - Transform Elements

```cpp
// Double all numbers
auto doubled = nums.map<int>([](const int& x) { return x * 2; });

// Convert to strings
auto strings = nums.map<std::string>([](const int& x) { 
    return std::to_string(x); 
});

// Extract property from struct
struct Person { std::string name; int age; };
FunctionalList<Person> people = ...;
auto names = people.map<std::string>([](const Person& p) { return p.name; });
```

### filter - Select Elements

```cpp
// Get even numbers
auto evens = nums.filter([](const int& x) { return x % 2 == 0; });

// Get positive numbers
auto positives = nums.filter([](const int& x) { return x > 0; });

// Get adults
auto adults = people.filter([](const Person& p) { return p.age >= 18; });
```

### reduce - Aggregate to Single Value

```cpp
// Sum all numbers
int sum = nums.reduce(0, [](int acc, const int& x) { return acc + x; });

// Find maximum
int max = nums.reduce(nums.at(0), [](int max, const int& x) { 
    return x > max ? x : max; 
});

// Concatenate strings
std::string concat = words.reduce(std::string(""), 
    [](std::string acc, const std::string& s) { 
        return acc + s + " "; 
    });
```

### sort - Custom Sorting

```cpp
// Ascending order (default)
nums.sort();

// Descending order
nums.sort([](const int& a, const int& b) { return a > b; });

// Sort strings by length
words.sort([](const std::string& a, const std::string& b) { 
    return a.length() < b.length(); 
});

// Sort people by age
people.sort([](const Person& a, const Person& b) { 
    return a.age < b.age; 
});
```

### forEach - Apply Side Effects

```cpp
// Print all elements
nums.forEach([](const int& x) { std::cout << x << " "; });

// Modify external state
int count = 0;
nums.forEach([&count](const int& x) { if (x > 0) count++; });
```

## Query Operations

```cpp
// Count matching elements
int evenCount = nums.count([](const int& x) { return x % 2 == 0; });

// Find first match (returns pointer or nullptr)
const int* found = nums.find([](const int& x) { return x > 10; });
if (found) { std::cout << *found; }

// Check if any match
bool hasNegative = nums.any([](const int& x) { return x < 0; });

// Check if all match
bool allPositive = nums.all([](const int& x) { return x >= 0; });
```

## Slicing and Manipulation

```cpp
// Take first 5 elements
auto first5 = nums.take(5);

// Skip first 3 elements
auto rest = nums.skip(3);

// Reverse order
auto reversed = nums.reverse();

// Remove duplicates
auto unique = nums.distinct();

// Sum all elements (requires operator+ for T)
int total = nums.sum();
```

## Method Chaining

```cpp
// Complex pipeline
auto result = nums
    .filter([](int x) { return x > 0; })           // Only positives
    .map<int>([](int x) { return x * x; })         // Square them
    .filter([](int x) { return x < 100; })         // Less than 100
    .take(5);                                       // First 5

// Statistical analysis
double average = nums
    .filter([](int x) { return x > 0; })
    .reduce(0, [](int acc, int x) { return acc + x; })
    / nums.count([](int x) { return x > 0; });
```

## Common Patterns

### Find Min/Max

```cpp
int min = nums.reduce(nums.at(0), [](int m, int x) { return x < m ? x : m; });
int max = nums.reduce(nums.at(0), [](int m, int x) { return x > m ? x : m; });
```

### Count Frequency

```cpp
std::map<int, int> freq;
nums.forEach([&freq](int x) { freq[x]++; });
```

### Filter and Transform

```cpp
// Get squares of even numbers
auto evenSquares = nums
    .filter([](int x) { return x % 2 == 0; })
    .map<int>([](int x) { return x * x; });
```

### Group by Condition

```cpp
auto evens = nums.filter([](int x) { return x % 2 == 0; });
auto odds = nums.filter([](int x) { return x % 2 != 0; });
```

### Top N by Score

```cpp
struct Student { std::string name; double score; };
FunctionalList<Student> students = ...;

auto top10 = students
    .sort([](const Student& a, const Student& b) { 
        return a.score > b.score; 
    })
    .take(10);
```

### Remove Outliers

```cpp
double mean = nums.sum() / nums.size();
auto filtered = nums.filter([mean](int x) { 
    return std::abs(x - mean) < 20; 
});
```

## Type Conversions

```cpp
// Convert to vector
std::vector<int> vec = nums.toVector();

// Convert types
auto doubles = nums.map<double>([](int x) { return (double)x; });
auto strings = nums.map<std::string>([](int x) { return std::to_string(x); });
```

## Working with Structs

```cpp
struct Person {
    std::string name;
    int age;
    double salary;
};

FunctionalList<Person> people = ...;

// Filter adults
auto adults = people.filter([](const Person& p) { return p.age >= 18; });

// Get names
auto names = people.map<std::string>([](const Person& p) { return p.name; });

// Average salary
double avgSalary = people.reduce(0.0, 
    [](double acc, const Person& p) { return acc + p.salary; }
) / people.size();

// Sort by salary (descending)
people.sort([](const Person& a, const Person& b) { 
    return a.salary > b.salary; 
});
```

## Error Handling

```cpp
// Check before accessing
if (!list.empty()) {
    auto first = list.at(0);
}

// Check find result
auto* found = list.find([](int x) { return x > 100; });
if (found) {
    std::cout << "Found: " << *found << "\n";
} else {
    std::cout << "Not found\n";
}

// Bounds checking (throws std::out_of_range)
try {
    auto item = list.at(1000);
} catch (const std::out_of_range& e) {
    std::cerr << "Index out of range\n";
}
```

## Performance Tips

1. **Use const references in lambdas** to avoid copies:
   ```cpp
   .filter([](const T& x) { ... })  // Good
   .filter([](T x) { ... })         // Bad - copies each element
   ```

2. **Use any() instead of count() for existence checks**:
   ```cpp
   if (list.any([](int x) { return x > 100; }))  // Stops at first match
   if (list.count([](int x) { return x > 100; }) > 0)  // Scans everything
   ```

3. **Chain operations to avoid intermediate lists**:
   ```cpp
   // Good - one pass
   auto result = list.filter(...).map(...);
   
   // Bad - creates intermediate list
   auto temp = list.filter(...);
   auto result = temp.map(...);
   ```

4. **Use references in forEach to avoid copies**:
   ```cpp
   list.forEach([](const T& x) { ... });  // No copy
   ```
