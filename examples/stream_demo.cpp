#include <iostream>
#include "../src/StreamReader.hpp"
#include "../src/FunctionalList.hpp"

using namespace std;

void demo_file_stream()
{
    cout << "\n=== Demo 1: Reading from File Stream ===\n";

    auto lines = StreamReader::readLinesFromFile("data/students.csv");
    cout << "Read " << lines.size() << " lines from students.csv\n";
    cout << "First 3 lines:\n";
    lines.take(3).forEach([](const string &line)
                          { cout << "  " << line << "\n"; });
}

void demo_word_stream()
{
    cout << "\n=== Demo 2: Reading Words from File ===\n";

    // Create a sample text file
    ofstream temp("temp_text.txt");
    temp << "functional programming is awesome\n";
    temp << "lambdas make code expressive\n";
    temp.close();

    auto words = StreamReader::readWordsFromFile("temp_text.txt");
    cout << "Words: ";
    words.forEach([](const string &w)
                  { cout << w << " "; });
    cout << "\n";

    // Count unique words
    auto unique = words.distinct();
    cout << "Total words: " << words.size() << "\n";
    cout << "Unique words: " << unique.size() << "\n";

    // Clean up
    remove("temp_text.txt");
}

void demo_network_simulation()
{
    cout << "\n=== Demo 3: Simulated Network Stream ===\n";

    string networkData = "user1: Hello World\n"
                         "user2: Functional programming rocks\n"
                         "user3: This is from network stream\n";

    cout << "Simulating network data reception...\n";
    auto lines = StreamReader::readFromNetworkSimulation(networkData);

    cout << "Received " << lines.size() << " messages:\n";
    lines.forEach([](const string &msg)
                  { cout << "  " << msg << "\n"; });
}

void demo_csv_parsing()
{
    cout << "\n=== Demo 4: CSV Stream Parsing ===\n";

    auto rows = StreamReader::readCSV("data/students.csv");
    cout << "Parsed " << rows.size() << " CSV rows\n";

    // Get student names (second column)
    auto names = rows.map<string>([](const FunctionalList<string> &row)
                                  { return row.size() > 1 ? row.at(1) : ""; })
                     .filter([](const string &name)
                             { return !name.empty(); });

    cout << "Student names (first 5):\n";
    names.take(5).forEach([](const string &name)
                          { cout << "  " << name << "\n"; });
}

void demo_number_stream()
{
    cout << "\n=== Demo 5: Number Stream Processing ===\n";

    // Create temp file with numbers
    ofstream temp("temp_numbers.txt");
    temp << "10 20 30 40 50 60 70 80 90 100";
    temp.close();

    auto numbers = StreamReader::readNumbersFromFile<int>("temp_numbers.txt");

    cout << "Numbers: ";
    numbers.forEach([](int n)
                    { cout << n << " "; });
    cout << "\n";

    // Process with functional operations
    auto evens = numbers.filter([](int n)
                                { return n % 2 == 0; });
    cout << "Even numbers: ";
    evens.forEach([](int n)
                  { cout << n << " "; });
    cout << "\n";

    int sum = numbers.sum();
    cout << "Sum: " << sum << "\n";

    // Count inversions
    FunctionalList<int> unsorted = FunctionalList<int>::from({5, 2, 8, 1, 9});
    cout << "\nInversions in [5,2,8,1,9]: " << unsorted.countInversions() << "\n";

    remove("temp_numbers.txt");
}

void demo_count_inversions()
{
    cout << "\n=== Demo 6: Counting Inversions ===\n";

    FunctionalList<int> sorted = FunctionalList<int>::from({1, 2, 3, 4, 5});
    cout << "Sorted [1,2,3,4,5] inversions: " << sorted.countInversions() << "\n";

    FunctionalList<int> reversed = FunctionalList<int>::from({5, 4, 3, 2, 1});
    cout << "Reversed [5,4,3,2,1] inversions: " << reversed.countInversions() << "\n";

    FunctionalList<int> mixed = FunctionalList<int>::from({3, 1, 4, 1, 5, 9, 2, 6});
    cout << "Mixed [3,1,4,1,5,9,2,6] inversions: " << mixed.countInversions() << "\n";

    cout << "\nInversion count measures how far a list is from being sorted.\n";
    cout << "Sorted list: 0 inversions\n";
    cout << "Reversed list: n(n-1)/2 inversions (maximum)\n";
}

int main()
{
    cout << "╔════════════════════════════════════════════════════════╗\n";
    cout << "║    Stream Processing & Network Support Demo           ║\n";
    cout << "║    Demonstrating File, Network, and Stream Reading    ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n";

    demo_file_stream();
    demo_word_stream();
    demo_network_simulation();
    demo_csv_parsing();
    demo_number_stream();
    demo_count_inversions();

    cout << "\n╔════════════════════════════════════════════════════════╗\n";
    cout << "║              All Stream Demos Complete!               ║\n";
    cout << "╚════════════════════════════════════════════════════════╝\n\n";

    return 0;
}
