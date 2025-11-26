#include <iostream>
#include <iomanip>
#include "../src/FunctionalList.hpp"

void printSeparator(const std::string &title)
{
    std::cout << "\n"
              << std::string(60, '=') << "\n";
    std::cout << "  " << title << "\n";
    std::cout << std::string(60, '=') << "\n";
}

void demo_basic_operations()
{
    printSeparator("DEMO 1: Basic Functional Operations");

    auto nums = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    std::cout << "Original list: ";
    nums.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n";

    // Map: Double all numbers
    auto doubled = nums.map<int>([](const int &x)
                                 { return x * 2; });
    std::cout << "Doubled:       ";
    doubled.forEach([](const int &x)
                    { std::cout << x << " "; });
    std::cout << "\n";

    // Filter: Get even numbers
    auto evens = nums.filter([](const int &x)
                             { return x % 2 == 0; });
    std::cout << "Evens only:    ";
    evens.forEach([](const int &x)
                  { std::cout << x << " "; });
    std::cout << "\n";

    // Reduce: Sum all numbers
    int sum = nums.reduce(0, [](int acc, const int &x)
                          { return acc + x; });
    std::cout << "Sum:           " << sum << "\n";

    // Reduce: Product
    int product = nums.take(4).reduce(1, [](int acc, const int &x)
                                      { return acc * x; });
    std::cout << "Product (1-4): " << product << "\n";
}

void demo_chaining()
{
    printSeparator("DEMO 2: Method Chaining");

    auto nums = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    std::cout << "Task: Get squares of even numbers less than 50\n\n";

    std::cout << "Step by step:\n";
    auto evens = nums.filter([](const int &x)
                             { return x % 2 == 0; });
    std::cout << "1. Filter evens: ";
    evens.forEach([](const int &x)
                  { std::cout << x << " "; });
    std::cout << "\n";

    auto squares = evens.map<int>([](const int &x)
                                  { return x * x; });
    std::cout << "2. Square them:  ";
    squares.forEach([](const int &x)
                    { std::cout << x << " "; });
    std::cout << "\n";

    auto filtered = squares.filter([](const int &x)
                                   { return x < 50; });
    std::cout << "3. Filter < 50:  ";
    filtered.forEach([](const int &x)
                     { std::cout << x << " "; });
    std::cout << "\n";

    std::cout << "\nChained version:\n";
    auto result = nums
                      .filter([](const int &x)
                              { return x % 2 == 0; })
                      .map<int>([](const int &x)
                                { return x * x; })
                      .filter([](const int &x)
                              { return x < 50; });

    std::cout << "Result:          ";
    result.forEach([](const int &x)
                   { std::cout << x << " "; });
    std::cout << "\n";
}

void demo_sorting()
{
    printSeparator("DEMO 3: Custom Sorting");

    auto nums = FunctionalList<int>::from({5, 2, 8, 1, 9, 3, 7, 4, 6});

    std::cout << "Original:    ";
    nums.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n";

    // Ascending
    FunctionalList<int> asc = nums;
    asc.sort([](const int &a, const int &b)
             { return a < b; });
    std::cout << "Ascending:   ";
    asc.forEach([](const int &x)
                { std::cout << x << " "; });
    std::cout << "\n";

    // Descending
    FunctionalList<int> desc = nums;
    desc.sort([](const int &a, const int &b)
              { return a > b; });
    std::cout << "Descending:  ";
    desc.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n";

    // Sort by distance from 5
    FunctionalList<int> byDist = nums;
    byDist.sort([](const int &a, const int &b)
                { return std::abs(a - 5) < std::abs(b - 5); });
    std::cout << "By dist(5):  ";
    byDist.forEach([](const int &x)
                   { std::cout << x << " "; });
    std::cout << "\n";
}

void demo_query_operations()
{
    printSeparator("DEMO 4: Query Operations");

    auto nums = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    std::cout << "List: ";
    nums.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n\n";

    // Count
    int evenCount = nums.count([](const int &x)
                               { return x % 2 == 0; });
    std::cout << "Count of evens:          " << evenCount << "\n";

    // Find
    const int *found = nums.find([](const int &x)
                                 { return x > 7; });
    std::cout << "First number > 7:        " << (found ? std::to_string(*found) : "not found") << "\n";

    // Any
    bool hasLarge = nums.any([](const int &x)
                             { return x > 5; });
    std::cout << "Has number > 5:          " << (hasLarge ? "yes" : "no") << "\n";

    // All
    bool allPositive = nums.all([](const int &x)
                                { return x > 0; });
    std::cout << "All positive:            " << (allPositive ? "yes" : "no") << "\n";

    // Sum
    std::cout << "Sum of all:              " << nums.sum() << "\n";
}

void demo_slicing()
{
    printSeparator("DEMO 5: Slicing and Manipulation");

    auto nums = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    std::cout << "Original:    ";
    nums.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n";

    auto first5 = nums.take(5);
    std::cout << "Take 5:      ";
    first5.forEach([](const int &x)
                   { std::cout << x << " "; });
    std::cout << "\n";

    auto skip5 = nums.skip(5);
    std::cout << "Skip 5:      ";
    skip5.forEach([](const int &x)
                  { std::cout << x << " "; });
    std::cout << "\n";

    auto reversed = nums.reverse();
    std::cout << "Reversed:    ";
    reversed.forEach([](const int &x)
                     { std::cout << x << " "; });
    std::cout << "\n";
}

void demo_distinct()
{
    printSeparator("DEMO 6: Distinct Values");

    auto nums = FunctionalList<int>::from({1, 2, 2, 3, 3, 3, 4, 4, 4, 4, 5, 5, 5, 5, 5});

    std::cout << "With duplicates: ";
    nums.forEach([](const int &x)
                 { std::cout << x << " "; });
    std::cout << "\n";

    auto unique = nums.distinct();
    std::cout << "Unique values:   ";
    unique.forEach([](const int &x)
                   { std::cout << x << " "; });
    std::cout << "\n";

    std::cout << "\nOriginal count:  " << nums.size() << "\n";
    std::cout << "Unique count:    " << unique.size() << "\n";
}

void demo_strings()
{
    printSeparator("DEMO 7: Working with Strings");

    auto words = FunctionalList<std::string>::from({"functional", "programming", "is", "awesome", "and", "expressive"});

    std::cout << "Words: ";
    words.forEach([](const std::string &s)
                  { std::cout << s << " "; });
    std::cout << "\n\n";

    // Filter long words
    auto longWords = words.filter([](const std::string &s)
                                  { return s.length() > 5; });
    std::cout << "Long words (>5 chars): ";
    longWords.forEach([](const std::string &s)
                      { std::cout << s << " "; });
    std::cout << "\n";

    // Map to lengths
    auto lengths = words.map<int>([](const std::string &s)
                                  { return s.length(); });
    std::cout << "Word lengths:          ";
    lengths.forEach([](const int &x)
                    { std::cout << x << " "; });
    std::cout << "\n";

    // Sort alphabetically
    FunctionalList<std::string> sorted = words;
    sorted.sort([](const std::string &a, const std::string &b)
                { return a < b; });
    std::cout << "Sorted:                ";
    sorted.forEach([](const std::string &s)
                   { std::cout << s << " "; });
    std::cout << "\n";

    // Sort by length
    FunctionalList<std::string> byLength = words;
    byLength.sort([](const std::string &a, const std::string &b)
                  { return a.length() < b.length(); });
    std::cout << "Sorted by length:      ";
    byLength.forEach([](const std::string &s)
                     { std::cout << s << " "; });
    std::cout << "\n";
}

void demo_statistics()
{
    printSeparator("DEMO 8: Statistical Analysis");

    auto scores = FunctionalList<double>::from({85.5, 72.0, 96.0, 48.5, 88.0, 34.5, 80.5, 91.0, 68.0, 56.5});

    std::cout << "Scores: ";
    scores.forEach([](const double &x)
                   { std::cout << std::fixed << std::setprecision(1) << x << " "; });
    std::cout << "\n\n";

    // Average
    double avg = scores.sum() / scores.size();
    std::cout << "Average:         " << std::fixed << std::setprecision(2) << avg << "\n";

    // Min and Max
    double min = scores.reduce(scores.at(0), [](double m, const double &x)
                               { return x < m ? x : m; });
    double max = scores.reduce(scores.at(0), [](double m, const double &x)
                               { return x > m ? x : m; });
    std::cout << "Minimum:         " << min << "\n";
    std::cout << "Maximum:         " << max << "\n";

    // Count passing (>= 40)
    int passing = scores.count([](const double &x)
                               { return x >= 40.0; });
    std::cout << "Passing (>=40):  " << passing << " out of " << scores.size() << "\n";

    // Percentage
    double passRate = (passing * 100.0) / scores.size();
    std::cout << "Pass rate:       " << std::setprecision(1) << passRate << "%\n";
}

struct Person
{
    std::string name;
    int age;
    double salary;

    Person(std::string n, int a, double s) : name(n), age(a), salary(s) {}
};

bool operator==(const Person &a, const Person &b)
{
    return a.name == b.name && a.age == b.age;
}

void demo_custom_type()
{
    printSeparator("DEMO 9: Custom Data Types");

    FunctionalList<Person> people;
    people.push_back(Person("Alice", 25, 50000));
    people.push_back(Person("Bob", 30, 60000));
    people.push_back(Person("Charlie", 22, 45000));
    people.push_back(Person("Diana", 28, 55000));
    people.push_back(Person("Eve", 35, 70000));

    std::cout << "Original list:\n";
    people.forEach([](const Person &p)
                   { std::cout << "  " << std::setw(10) << p.name
                               << "  Age: " << std::setw(2) << p.age
                               << "  Salary: $" << p.salary << "\n"; });

    // Filter adults
    auto adults = people.filter([](const Person &p)
                                { return p.age >= 25; });
    std::cout << "\nAdults (age >= 25): " << adults.size() << " people\n";

    // Extract names
    auto names = people.map<std::string>([](const Person &p)
                                         { return p.name; });
    std::cout << "Names: ";
    names.forEach([](const std::string &s)
                  { std::cout << s << " "; });
    std::cout << "\n";

    // Average salary
    double avgSalary = people.reduce(0.0,
                                     [](double acc, const Person &p)
                                     { return acc + p.salary; }) /
                       people.size();
    std::cout << "Average salary: $" << std::fixed << std::setprecision(2) << avgSalary << "\n";

    // Sort by salary (descending)
    FunctionalList<Person> bySalary = people;
    bySalary.sort([](const Person &a, const Person &b)
                  { return a.salary > b.salary; });
    std::cout << "\nSorted by salary (desc):\n";
    bySalary.forEach([](const Person &p)
                     { std::cout << "  " << std::setw(10) << p.name
                                 << "  $" << p.salary << "\n"; });
}

int main()
{
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗\n";
    std::cout << "║     FunctionalList<T> - Comprehensive Demonstration       ║\n";
    std::cout << "║              Functional-OO Programming in C++             ║\n";
    std::cout << "╚════════════════════════════════════════════════════════════╝\n";

    demo_basic_operations();
    demo_chaining();
    demo_sorting();
    demo_query_operations();
    demo_slicing();
    demo_distinct();
    demo_strings();
    demo_statistics();
    demo_custom_type();

    printSeparator("All Demonstrations Complete!");
    std::cout << "\nKey Takeaways:\n";
    std::cout << "  ✓ Functional operations enable declarative programming\n";
    std::cout << "  ✓ Lambdas allow flexible, reusable transformations\n";
    std::cout << "  ✓ Method chaining creates expressive pipelines\n";
    std::cout << "  ✓ Type-safe generics work with any data type\n";
    std::cout << "  ✓ Custom comparators enable flexible sorting\n";
    std::cout << "\n";

    return 0;
}
