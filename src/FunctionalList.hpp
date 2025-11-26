#pragma once
#include "IList.hpp"
#include "VectorList.hpp"
#include <memory>
#include <functional>
#include <stdexcept>
#include <initializer_list>

using namespace std;

/**
 * FunctionalList<T> - A functional wrapper around IList<T>
 *
 * Provides higher-order functional operations:
 * - map: Transform elements
 * - filter: Select elements based on predicate
 * - reduce: Aggregate elements into a single value
 * - forEach: Apply side-effects to each element
 * - sort: Sort with custom comparator
 * - count: Count elements matching predicate
 * - find: Find first element matching predicate
 *
 * Design: Uses composition to wrap existing IList implementations
 * without modifying them (Open-Closed Principle)
 */
template <class T>
class FunctionalList
{
private:
    unique_ptr<IList<T>> data;

public:
    // Constructors
    FunctionalList() : data(make_unique<VectorList<T>>()) {}

    explicit FunctionalList(unique_ptr<IList<T>> list)
        : data(move(list)) {}

    // Factory method to create from initializer list
    static FunctionalList<T> from(initializer_list<T> items)
    {
        FunctionalList<T> list;
        for (const auto &item : items)
        {
            list.push_back(item);
        }
        return list;
    }

    // Factory method to create from vector
    static FunctionalList<T> from(const vector<T> &items)
    {
        FunctionalList<T> list;
        for (const auto &item : items)
        {
            list.push_back(item);
        }
        return list;
    }

    // Copy constructor - deep copy
    FunctionalList(const FunctionalList<T> &other)
        : data(make_unique<VectorList<T>>())
    {
        for (int i = 0; i < other.size(); ++i)
        {
            data->push_back(other.at(i));
        }
    }

    // Move constructor
    FunctionalList(FunctionalList<T> &&other) noexcept
        : data(move(other.data)) {}

    // Copy assignment
    FunctionalList<T> &operator=(const FunctionalList<T> &other)
    {
        if (this != &other)
        {
            data = make_unique<VectorList<T>>();
            for (int i = 0; i < other.size(); ++i)
            {
                data->push_back(other.at(i));
            }
        }
        return *this;
    }

    // Move assignment
    FunctionalList<T> &operator=(FunctionalList<T> &&other) noexcept
    {
        if (this != &other)
        {
            data = move(other.data);
        }
        return *this;
    }

    // Basic accessors
    int size() const { return data->size(); }
    bool empty() const { return data->empty(); }
    T &at(int i) { return data->at(i); }
    const T &at(int i) const { return data->at(i); }

    // Basic modifiers
    void push_back(const T &x) { data->push_back(x); }
    void push_front(const T &x) { data->push_front(x); }
    void insert(int i, const T &x) { data->insert(i, x); }
    void erase(int i) { data->erase(i); }
    void clear()
    {
        while (!empty())
        {
            data->erase(0);
        }
    }

    // ========== FUNCTIONAL OPERATIONS ==========

    /**
     * map: Transform each element using a mapping function
     * @param fn: Function that transforms T -> R
     * @return: New FunctionalList<R> with transformed elements
     *
     * Example: list.map<int>([](double x) { return (int)x; })
     */
    template <typename R>
    FunctionalList<R> map(function<R(const T &)> fn) const
    {
        FunctionalList<R> result;
        for (int i = 0; i < size(); ++i)
        {
            result.push_back(fn(at(i)));
        }
        return result;
    }

    /**
     * filter: Select elements that satisfy a predicate
     * @param predicate: Function that returns true for elements to keep
     * @return: New FunctionalList<T> with filtered elements
     *
     * Example: list.filter([](int x) { return x > 0; })
     */
    FunctionalList<T> filter(function<bool(const T &)> predicate) const
    {
        FunctionalList<T> result;
        for (int i = 0; i < size(); ++i)
        {
            if (predicate(at(i)))
            {
                result.push_back(at(i));
            }
        }
        return result;
    }

    /**
     * reduce: Aggregate all elements into a single value
     * @param init: Initial accumulator value
     * @param fn: Function that combines accumulator and element
     * @return: Final accumulated value
     *
     * Example: list.reduce(0, [](int acc, int x) { return acc + x; })
     */
    template <typename R, typename F>
    R reduce(R init, F fn) const
    {
        R acc = init;
        for (int i = 0; i < size(); ++i)
        {
            acc = fn(acc, at(i));
        }
        return acc;
    }

    /**
     * forEach: Apply a side-effect function to each element
     * @param fn: Function to apply to each element
     *
     * Example: list.forEach([](int x) { cout << x << " "; })
     */
    void forEach(function<void(const T &)> fn) const
    {
        for (int i = 0; i < size(); ++i)
        {
            fn(at(i));
        }
    }

    /**
     * count: Count elements that satisfy a predicate
     * @param predicate: Function that returns true for elements to count
     * @return: Number of elements satisfying the predicate
     *
     * Example: list.count([](int x) { return x % 2 == 0; })
     */
    int count(function<bool(const T &)> predicate) const
    {
        int cnt = 0;
        for (int i = 0; i < size(); ++i)
        {
            if (predicate(at(i)))
            {
                ++cnt;
            }
        }
        return cnt;
    }

    /**
     * find: Find the first element that satisfies a predicate
     * @param predicate: Function that returns true for target element
     * @return: Pointer to found element, or nullptr if not found
     *
     * Example: auto* p = list.find([](int x) { return x > 10; })
     */
    const T *find(function<bool(const T &)> predicate) const
    {
        for (int i = 0; i < size(); ++i)
        {
            if (predicate(at(i)))
            {
                return &at(i);
            }
        }
        return nullptr;
    }

    T *find(function<bool(const T &)> predicate)
    {
        for (int i = 0; i < size(); ++i)
        {
            if (predicate(at(i)))
            {
                return &at(i);
            }
        }
        return nullptr;
    }

    /**
     * sort: Sort elements using a custom comparator
     * @param comparator: Function that returns true if a < b (for ascending)
     * Uses quicksort algorithm (in-place)
     *
     * Example: list.sort([](int a, int b) { return a > b; }) // descending
     */
    void sort(function<bool(const T &, const T &)> comparator)
    {
        if (size() <= 1)
            return;
        quicksort(0, size() - 1, comparator);
    }

    /**
     * sort: Sort elements using default operator< (ascending)
     */
    void sort()
    {
        sort([](const T &a, const T &b)
             { return a < b; });
    }

    /**
     * any: Check if any element satisfies the predicate
     * @param predicate: Function that returns true for matching elements
     * @return: true if at least one element matches
     */
    bool any(function<bool(const T &)> predicate) const
    {
        for (int i = 0; i < size(); ++i)
        {
            if (predicate(at(i)))
            {
                return true;
            }
        }
        return false;
    }

    /**
     * all: Check if all elements satisfy the predicate
     * @param predicate: Function that returns true for matching elements
     * @return: true if all elements match
     */
    bool all(function<bool(const T &)> predicate) const
    {
        for (int i = 0; i < size(); ++i)
        {
            if (!predicate(at(i)))
            {
                return false;
            }
        }
        return true;
    }

    /**
     * take: Take first n elements
     * @param n: Number of elements to take
     * @return: New FunctionalList with first n elements
     */
    FunctionalList<T> take(int n) const
    {
        FunctionalList<T> result;
        int limit = (n < size()) ? n : size();
        for (int i = 0; i < limit; ++i)
        {
            result.push_back(at(i));
        }
        return result;
    }

    /**
     * skip: Skip first n elements
     * @param n: Number of elements to skip
     * @return: New FunctionalList with remaining elements
     */
    FunctionalList<T> skip(int n) const
    {
        FunctionalList<T> result;
        for (int i = n; i < size(); ++i)
        {
            result.push_back(at(i));
        }
        return result;
    }

    /**
     * reverse: Reverse the order of elements
     * @return: New FunctionalList with reversed elements
     */
    FunctionalList<T> reverse() const
    {
        FunctionalList<T> result;
        for (int i = size() - 1; i >= 0; --i)
        {
            result.push_back(at(i));
        }
        return result;
    }

    /**
     * distinct: Remove duplicate elements (keeps first occurrence)
     * Note: Requires operator== for type T
     * @return: New FunctionalList with unique elements
     */
    FunctionalList<T> distinct() const
    {
        FunctionalList<T> result;
        for (int i = 0; i < size(); ++i)
        {
            bool found = false;
            for (int j = 0; j < result.size(); ++j)
            {
                if (result.at(j) == at(i))
                {
                    found = true;
                    break;
                }
            }
            if (!found)
            {
                result.push_back(at(i));
            }
        }
        return result;
    }

    /**
     * sum: Sum all elements (requires operator+ and default constructor for T)
     * @return: Sum of all elements
     */
    T sum() const
    {
        if (empty())
            return T();
        T result = at(0);
        for (int i = 1; i < size(); ++i)
        {
            result = result + at(i);
        }
        return result;
    }

    /**
     * toVector: Convert to vector
     * @return: vector containing all elements
     */
    vector<T> toVector() const
    {
        vector<T> result;
        for (int i = 0; i < size(); ++i)
        {
            result.push_back(at(i));
        }
        return result;
    }

    /**
     * countInversions: Count the number of inversions in the list
     * An inversion is a pair of indices (i, j) where i < j but at(i) > at(j)
     * This is useful for measuring how far a list is from being sorted
     *
     * @return: Number of inversions
     *
     * Example: [3, 1, 2] has 2 inversions: (3,1) and (3,2)
     */
    int countInversions() const
    {
        int count = 0;
        for (int i = 0; i < size(); ++i)
        {
            for (int j = i + 1; j < size(); ++j)
            {
                if (at(i) > at(j))
                {
                    count++;
                }
            }
        }
        return count;
    }

private:
    // Helper method for quicksort
    void quicksort(int left, int right, function<bool(const T &, const T &)> comp)
    {
        if (left >= right)
            return;

        int pivotIdx = partition(left, right, comp);
        quicksort(left, pivotIdx - 1, comp);
        quicksort(pivotIdx + 1, right, comp);
    }

    // Partition for quicksort
    int partition(int left, int right, function<bool(const T &, const T &)> comp)
    {
        // Choose middle element as pivot
        int mid = left + (right - left) / 2;
        data->swap(mid, right);

        const T &pivot = at(right);
        int i = left - 1;

        for (int j = left; j < right; ++j)
        {
            if (comp(at(j), pivot))
            {
                ++i;
                data->swap(i, j);
            }
        }

        data->swap(i + 1, right);
        return i + 1;
    }
};
