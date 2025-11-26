#include <iostream>
#include <cassert>
#include <string>
#include "../src/FunctionalList.hpp"

// Test counter
int tests_passed = 0;
int tests_failed = 0;

#define TEST(name) void test_##name()
#define RUN_TEST(name)                                   \
    do                                                   \
    {                                                    \
        try                                              \
        {                                                \
            std::cout << "Running " #name "... ";        \
            test_##name();                               \
            std::cout << "PASSED\n";                     \
            tests_passed++;                              \
        }                                                \
        catch (const std::exception &e)                  \
        {                                                \
            std::cout << "FAILED: " << e.what() << "\n"; \
            tests_failed++;                              \
        }                                                \
    } while (0)

// Test map function
TEST(map)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5});

    auto doubled = list.map<int>([](const int &x)
                                 { return x * 2; });

    assert(doubled.size() == 5);
    assert(doubled.at(0) == 2);
    assert(doubled.at(1) == 4);
    assert(doubled.at(2) == 6);
    assert(doubled.at(3) == 8);
    assert(doubled.at(4) == 10);
}

// Test filter function
TEST(filter)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    auto evens = list.filter([](const int &x)
                             { return x % 2 == 0; });

    assert(evens.size() == 5);
    assert(evens.at(0) == 2);
    assert(evens.at(1) == 4);
    assert(evens.at(2) == 6);
    assert(evens.at(3) == 8);
    assert(evens.at(4) == 10);
}

// Test reduce function
TEST(reduce)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5});

    int sum = list.reduce(0, [](int acc, const int &x)
                          { return acc + x; });
    assert(sum == 15);

    int product = list.reduce(1, [](int acc, const int &x)
                              { return acc * x; });
    assert(product == 120);
}

// Test sort with custom comparator (ascending)
TEST(sort_ascending)
{
    FunctionalList<int> list = FunctionalList<int>::from({5, 2, 8, 1, 9, 3});

    list.sort([](const int &a, const int &b)
              { return a < b; });

    assert(list.at(0) == 1);
    assert(list.at(1) == 2);
    assert(list.at(2) == 3);
    assert(list.at(3) == 5);
    assert(list.at(4) == 8);
    assert(list.at(5) == 9);
}

// Test sort with custom comparator (descending)
TEST(sort_descending)
{
    FunctionalList<int> list = FunctionalList<int>::from({5, 2, 8, 1, 9, 3});

    list.sort([](const int &a, const int &b)
              { return a > b; });

    assert(list.at(0) == 9);
    assert(list.at(1) == 8);
    assert(list.at(2) == 5);
    assert(list.at(3) == 3);
    assert(list.at(4) == 2);
    assert(list.at(5) == 1);
}

// Test chaining operations
TEST(chaining)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    // Filter evens, map to squares, then reduce to sum
    auto evens = list.filter([](const int &x)
                             { return x % 2 == 0; });
    auto squares = evens.map<int>([](const int &x)
                                  { return x * x; });
    int sum = squares.reduce(0, [](int acc, const int &x)
                             { return acc + x; });

    // 2^2 + 4^2 + 6^2 + 8^2 + 10^2 = 4 + 16 + 36 + 64 + 100 = 220
    assert(sum == 220);
}

// Test count function
TEST(count)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    int evenCount = list.count([](const int &x)
                               { return x % 2 == 0; });
    assert(evenCount == 5);

    int greaterThan5 = list.count([](const int &x)
                                  { return x > 5; });
    assert(greaterThan5 == 5);
}

// Test find function
TEST(find)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5});

    const int *found = list.find([](const int &x)
                                 { return x > 3; });
    assert(found != nullptr);
    assert(*found == 4);

    const int *notFound = list.find([](const int &x)
                                    { return x > 10; });
    assert(notFound == nullptr);
}

// Test any and all
TEST(any_all)
{
    FunctionalList<int> list = FunctionalList<int>::from({2, 4, 6, 8, 10});

    assert(list.all([](const int &x)
                    { return x % 2 == 0; }) == true);
    assert(list.any([](const int &x)
                    { return x > 8; }) == true);
    assert(list.any([](const int &x)
                    { return x > 20; }) == false);
}

// Test take and skip
TEST(take_skip)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5, 6, 7, 8, 9, 10});

    auto first5 = list.take(5);
    assert(first5.size() == 5);
    assert(first5.at(0) == 1);
    assert(first5.at(4) == 5);

    auto skip5 = list.skip(5);
    assert(skip5.size() == 5);
    assert(skip5.at(0) == 6);
    assert(skip5.at(4) == 10);
}

// Test reverse
TEST(reverse)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5});

    auto reversed = list.reverse();
    assert(reversed.at(0) == 5);
    assert(reversed.at(1) == 4);
    assert(reversed.at(2) == 3);
    assert(reversed.at(3) == 2);
    assert(reversed.at(4) == 1);
}

// Test distinct
TEST(distinct)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 2, 3, 3, 3, 4, 4, 5});

    auto unique = list.distinct();
    assert(unique.size() == 5);
    assert(unique.at(0) == 1);
    assert(unique.at(1) == 2);
    assert(unique.at(2) == 3);
    assert(unique.at(3) == 4);
    assert(unique.at(4) == 5);
}

// Test sum
TEST(sum)
{
    FunctionalList<int> list = FunctionalList<int>::from({1, 2, 3, 4, 5});
    assert(list.sum() == 15);

    FunctionalList<double> dlist = FunctionalList<double>::from({1.5, 2.5, 3.0});
    assert(dlist.sum() == 7.0);
}

// Test with strings (map)
TEST(string_operations)
{
    FunctionalList<std::string> words = FunctionalList<std::string>::from(
        {"hello", "world", "functional", "programming"});

    // Map to lengths
    auto lengths = words.map<int>([](const std::string &s)
                                  { return s.length(); });
    assert(lengths.at(0) == 5);
    assert(lengths.at(1) == 5);
    assert(lengths.at(2) == 10);
    assert(lengths.at(3) == 11);

    // Filter words longer than 5 chars
    auto longWords = words.filter([](const std::string &s)
                                  { return s.length() > 5; });
    assert(longWords.size() == 2);
}

// Test sort with strings
TEST(sort_strings)
{
    FunctionalList<std::string> words = FunctionalList<std::string>::from(
        {"zebra", "apple", "mango", "banana"});

    words.sort([](const std::string &a, const std::string &b)
               { return a < b; });

    assert(words.at(0) == "apple");
    assert(words.at(1) == "banana");
    assert(words.at(2) == "mango");
    assert(words.at(3) == "zebra");
}

// Test with custom struct
struct Person
{
    std::string name;
    int age;

    Person(const std::string &n, int a) : name(n), age(a) {}

    bool operator==(const Person &other) const
    {
        return name == other.name && age == other.age;
    }
};

TEST(custom_struct)
{
    FunctionalList<Person> people;
    people.push_back(Person("Alice", 25));
    people.push_back(Person("Bob", 30));
    people.push_back(Person("Charlie", 22));

    // Sort by age
    people.sort([](const Person &a, const Person &b)
                { return a.age < b.age; });
    assert(people.at(0).name == "Charlie");
    assert(people.at(1).name == "Alice");
    assert(people.at(2).name == "Bob");

    // Filter adults
    auto adults = people.filter([](const Person &p)
                                { return p.age >= 25; });
    assert(adults.size() == 2);

    // Map to names
    auto names = people.map<std::string>([](const Person &p)
                                         { return p.name; });
    assert(names.at(0) == "Charlie");
    assert(names.at(1) == "Alice");
    assert(names.at(2) == "Bob");
}

int main()
{
    std::cout << "=== Testing FunctionalList ===\n\n";

    RUN_TEST(map);
    RUN_TEST(filter);
    RUN_TEST(reduce);
    RUN_TEST(sort_ascending);
    RUN_TEST(sort_descending);
    RUN_TEST(chaining);
    RUN_TEST(count);
    RUN_TEST(find);
    RUN_TEST(any_all);
    RUN_TEST(take_skip);
    RUN_TEST(reverse);
    RUN_TEST(distinct);
    RUN_TEST(sum);
    RUN_TEST(string_operations);
    RUN_TEST(sort_strings);
    RUN_TEST(custom_struct);

    std::cout << "\n=== Test Summary ===\n";
    std::cout << "Passed: " << tests_passed << "\n";
    std::cout << "Failed: " << tests_failed << "\n";

    if (tests_failed == 0)
    {
        std::cout << "\nAll tests passed! ✓\n";
        return 0;
    }
    else
    {
        std::cout << "\nSome tests failed! ✗\n";
        return 1;
    }
}
