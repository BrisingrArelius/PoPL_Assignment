#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <filesystem>
#include "../src/FunctionalList.hpp"
#include "../src/StreamReader.hpp"

using namespace std;
namespace fs = std::filesystem;

/**
 * Keyword Frequency Analyzer
 *
 * Given a directory full of text files and a keyword file, this program:
 * 1. Reads all keywords from the keyword file
 * 2. Scans all text files in the directory
 * 3. Counts occurrences of each keyword across all files
 * 4. Outputs keywords in decreasing order of frequency
 *
 * Demonstrates Functional-OO Programming:
 * - map: Transform text to lowercase, extract words
 * - filter: Select matching keywords
 * - reduce: Aggregate counts across files
 * - sort: Order by frequency (descending)
 * - forEach: Process files, display results
 *
 * This is THE example use case from the assignment specification.
 */

struct KeywordCount
{
    string keyword;
    int count;

    KeywordCount() : keyword(""), count(0) {}
    KeywordCount(const string &kw, int c) : keyword(kw), count(c) {}

    void display() const
    {
        cout << setw(20) << left << keyword
             << setw(10) << right << count << "\n";
    }
};

bool operator==(const KeywordCount &a, const KeywordCount &b)
{
    return a.keyword == b.keyword;
}

class KeywordAnalyzer
{
private:
    FunctionalList<string> keywords;
    FunctionalList<string> dataFiles;
    FunctionalList<KeywordCount> results;

    /**
     * Normalize text: convert to lowercase, remove punctuation
     * FUNCTIONAL: Pure transformation function
     */
    string normalize(const string &text) const
    {
        return FunctionalList<char>::from(vector<char>(text.begin(), text.end()))
            .map<char>([](const char &c)
                       { return tolower(c); })
            .filter([](const char &c)
                    { return isalnum(c) || isspace(c); })
            .reduce(string(""), [](const string &acc, const char &c)
                    { return acc + c; });
    }

    /**
     * Extract words from text
     * FUNCTIONAL: Transform text into word list
     */
    FunctionalList<string> extractWords(const string &text) const
    {
        FunctionalList<string> words;
        istringstream stream(text);
        string word;

        while (stream >> word)
        {
            string normalized = normalize(word);
            if (!normalized.empty())
            {
                words.push_back(normalized);
            }
        }

        return words;
    }

    /**
     * Count keyword occurrences in a single file
     * FUNCTIONAL: Use filter and count operations
     */
    int countKeywordInFile(const string &keyword, const string &filePath) const
    {
        try
        {
            // Read entire file content
            ifstream file(filePath);
            if (!file.is_open())
            {
                cerr << "Warning: Could not open " << filePath << "\n";
                return 0;
            }

            stringstream buffer;
            buffer << file.rdbuf();
            string content = buffer.str();
            file.close();

            // Extract words and count matches
            // FUNCTIONAL: filter + count
            auto words = extractWords(content);
            string normalizedKeyword = normalize(keyword);

            return words.count([normalizedKeyword](const string &word)
                               { return word == normalizedKeyword; });
        }
        catch (const exception &e)
        {
            cerr << "Error reading " << filePath << ": " << e.what() << "\n";
            return 0;
        }
    }

    /**
     * Count keyword occurrences across all files
     * FUNCTIONAL: Use reduce to aggregate counts
     */
    int countKeywordInAllFiles(const string &keyword) const
    {
        // FUNCTIONAL: reduce operation to sum counts across all files
        return dataFiles.reduce(0, [this, keyword](int acc, const string &file)
                                { return acc + countKeywordInFile(keyword, file); });
    }

public:
    /**
     * Load keywords from a keyword file
     * Format: whitespace-separated keywords
     */
    bool loadKeywords(const string &keywordFile)
    {
        try
        {
            ifstream file(keywordFile);
            if (!file.is_open())
            {
                cerr << "Error: Cannot open keyword file: " << keywordFile << "\n";
                return false;
            }

            keywords = FunctionalList<string>();
            string word;

            while (file >> word)
            {
                keywords.push_back(word);
            }

            file.close();

            cout << "Loaded " << keywords.size() << " keywords from "
                 << keywordFile << "\n";

            return true;
        }
        catch (const exception &e)
        {
            cerr << "Error loading keywords: " << e.what() << "\n";
            return false;
        }
    }

    /**
     * Scan directory for text files
     * FUNCTIONAL: filter files by extension
     */
    bool scanDirectory(const string &dirPath)
    {
        try
        {
            if (!fs::exists(dirPath))
            {
                cerr << "Error: Directory does not exist: " << dirPath << "\n";
                return false;
            }

            dataFiles = FunctionalList<string>();

            // Scan directory for .txt files
            for (const auto &entry : fs::directory_iterator(dirPath))
            {
                if (entry.is_regular_file())
                {
                    string path = entry.path().string();
                    string ext = entry.path().extension().string();

                    // Accept .txt files and files without extension
                    if (ext == ".txt" || ext == ".md" || ext == "")
                    {
                        dataFiles.push_back(path);
                    }
                }
            }

            cout << "Found " << dataFiles.size() << " text files in "
                 << dirPath << "\n";

            return dataFiles.size() > 0;
        }
        catch (const exception &e)
        {
            cerr << "Error scanning directory: " << e.what() << "\n";
            return false;
        }
    }

    /**
     * Process all keywords and count frequencies
     * FUNCTIONAL: map keywords to KeywordCount objects
     */
    void analyzeKeywords()
    {
        cout << "\nAnalyzing keyword frequencies...\n";

        // FUNCTIONAL: map operation - transform each keyword to KeywordCount
        results = keywords.map<KeywordCount>([this](const string &keyword)
                                             {
            int count = countKeywordInAllFiles(keyword);
            cout << "  Processing: " << setw(20) << left << keyword 
                 << " -> " << count << " occurrences\n";
            return KeywordCount(keyword, count); });

        // FUNCTIONAL: sort by frequency (descending)
        results.sort([](const KeywordCount &a, const KeywordCount &b)
                     {
                         return a.count > b.count; // Descending order
                     });
    }

    /**
     * Display results
     * FUNCTIONAL: forEach for side-effects
     */
    void displayResults() const
    {
        cout << "\n"
             << string(60, '=') << "\n";
        cout << "KEYWORD FREQUENCY ANALYSIS RESULTS\n";
        cout << string(60, '=') << "\n";
        cout << setw(20) << left << "Keyword"
             << setw(10) << right << "Count" << "\n";
        cout << string(60, '-') << "\n";

        // FUNCTIONAL: forEach to display each result
        results.forEach([](const KeywordCount &kc)
                        { kc.display(); });

        cout << string(60, '=') << "\n";

        // Statistics using functional operations
        if (!results.empty())
        {
            // FUNCTIONAL: reduce to find total occurrences
            int totalOccurrences = results.reduce(0, [](int acc, const KeywordCount &kc)
                                                  { return acc + kc.count; });

            // FUNCTIONAL: count keywords with at least one occurrence
            int keywordsFound = results.count([](const KeywordCount &kc)
                                              { return kc.count > 0; });

            cout << "\nStatistics:\n";
            cout << "  Total keywords searched: " << results.size() << "\n";
            cout << "  Keywords found: " << keywordsFound << "\n";
            cout << "  Total occurrences: " << totalOccurrences << "\n";
            cout << "  Average occurrences per keyword: "
                 << (results.size() > 0 ? (double)totalOccurrences / results.size() : 0)
                 << "\n";
        }
    }

    /**
     * Get top N keywords
     * FUNCTIONAL: take operation
     */
    FunctionalList<KeywordCount> getTopN(int n) const
    {
        return results.take(n);
    }

    /**
     * Filter keywords by minimum count
     * FUNCTIONAL: filter operation
     */
    FunctionalList<KeywordCount> filterByMinCount(int minCount) const
    {
        return results.filter([minCount](const KeywordCount &kc)
                              { return kc.count >= minCount; });
    }

    /**
     * Save results to file
     */
    bool saveResults(const string &outputFile) const
    {
        try
        {
            ofstream file(outputFile);
            if (!file.is_open())
            {
                cerr << "Error: Cannot write to " << outputFile << "\n";
                return false;
            }

            file << "Keyword,Count\n";

            results.forEach([&file](const KeywordCount &kc)
                            { file << kc.keyword << "," << kc.count << "\n"; });

            file.close();
            cout << "\nResults saved to: " << outputFile << "\n";

            return true;
        }
        catch (const exception &e)
        {
            cerr << "Error saving results: " << e.what() << "\n";
            return false;
        }
    }
};

/**
 * Create sample data files for testing
 */
void createSampleData()
{
    fs::create_directories("data/textfiles");

    // Sample text files with different content
    vector<pair<string, string>> sampleFiles = {
        {"data/textfiles/programming.txt",
         "Functional programming is a programming paradigm. "
         "Object oriented programming is another paradigm. "
         "Functional programming focuses on what to compute. "
         "Procedural programming focuses on how to compute. "
         "Lambda functions are key to functional programming."},

        {"data/textfiles/languages.txt",
         "C++ supports functional programming with lambdas. "
         "Java also supports functional programming. "
         "Python is great for functional programming. "
         "Haskell is a pure functional language."},

        {"data/textfiles/concepts.txt",
         "Higher order functions are essential. "
         "Map, filter, and reduce are common operations. "
         "Functional programming uses immutable data. "
         "Lambdas make functional programming easier."}};

    for (const auto &[filename, content] : sampleFiles)
    {
        ofstream file(filename);
        file << content;
        file.close();
    }

    // Create keyword file
    ofstream kwFile("data/keywords.txt");
    kwFile << "functional programming lambda map filter reduce "
           << "object oriented procedural C++ Java Python "
           << "paradigm compute function immutable";
    kwFile.close();

    cout << "Sample data created in data/textfiles/\n";
    cout << "Keyword file created: data/keywords.txt\n\n";
}

/**
 * Interactive menu
 */
void showMenu()
{
    cout << "\n"
         << string(60, '=') << "\n";
    cout << "KEYWORD FREQUENCY ANALYZER\n";
    cout << string(60, '=') << "\n";
    cout << "1. Load keyword file\n";
    cout << "2. Scan directory for data files\n";
    cout << "3. Analyze keyword frequencies\n";
    cout << "4. Display results\n";
    cout << "5. Show top N keywords\n";
    cout << "6. Filter by minimum count\n";
    cout << "7. Save results to file\n";
    cout << "8. Create sample data (for testing)\n";
    cout << "9. Run complete analysis\n";
    cout << "0. Exit\n";
    cout << string(60, '=') << "\n";
    cout << "Choice: ";
}

int main(int argc, char *argv[])
{
    KeywordAnalyzer analyzer;

    // Command-line mode: quick analysis
    if (argc == 3)
    {
        string keywordFile = argv[1];
        string dataDir = argv[2];

        cout << "Running keyword frequency analysis...\n\n";

        if (analyzer.loadKeywords(keywordFile) &&
            analyzer.scanDirectory(dataDir))
        {
            analyzer.analyzeKeywords();
            analyzer.displayResults();
            analyzer.saveResults("keyword_results.csv");
        }

        return 0;
    }

    // Interactive menu mode
    cout << "KEYWORD FREQUENCY ANALYZER\n";
    cout << "Demonstrates: Functional-OO Programming\n\n";

    if (argc != 1)
    {
        cout << "Usage:\n";
        cout << "  Interactive mode: " << argv[0] << "\n";
        cout << "  Quick analysis:   " << argv[0]
             << " <keyword_file> <data_directory>\n\n";
    }

    bool keywordsLoaded = false;
    bool filesScanned = false;
    bool analyzed = false;

    while (true)
    {
        showMenu();

        int choice;
        if (!(cin >> choice))
        {
            // Handle input failure (EOF or invalid input)
            if (cin.eof())
            {
                cout << "\nEnd of input. Exiting.\n";
                break;
            }
            cin.clear();             // Clear error flags
            cin.ignore(10000, '\n'); // Ignore bad input
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
        cin.ignore(); // Clear newline

        switch (choice)
        {
        case 1:
        {
            cout << "Enter keyword file path: ";
            string path;
            getline(cin, path);
            keywordsLoaded = analyzer.loadKeywords(path);
            analyzed = false;
            break;
        }

        case 2:
        {
            cout << "Enter data directory path: ";
            string path;
            getline(cin, path);
            filesScanned = analyzer.scanDirectory(path);
            analyzed = false;
            break;
        }

        case 3:
        {
            if (!keywordsLoaded)
            {
                cout << "Error: Load keywords first (option 1)\n";
            }
            else if (!filesScanned)
            {
                cout << "Error: Scan directory first (option 2)\n";
            }
            else
            {
                analyzer.analyzeKeywords();
                analyzed = true;
            }
            break;
        }

        case 4:
        {
            if (!analyzed)
            {
                cout << "Error: Run analysis first (option 3)\n";
            }
            else
            {
                analyzer.displayResults();
            }
            break;
        }

        case 5:
        {
            if (!analyzed)
            {
                cout << "Error: Run analysis first (option 3)\n";
            }
            else
            {
                cout << "Enter N (number of top keywords): ";
                int n;
                cin >> n;

                auto topN = analyzer.getTopN(n);
                cout << "\nTop " << n << " Keywords:\n";
                cout << string(30, '-') << "\n";
                topN.forEach([](const KeywordCount &kc)
                             { kc.display(); });
            }
            break;
        }

        case 6:
        {
            if (!analyzed)
            {
                cout << "Error: Run analysis first (option 3)\n";
            }
            else
            {
                cout << "Enter minimum count: ";
                int minCount;
                cin >> minCount;

                auto filtered = analyzer.filterByMinCount(minCount);
                cout << "\nKeywords with count >= " << minCount << ":\n";
                cout << string(30, '-') << "\n";
                filtered.forEach([](const KeywordCount &kc)
                                 { kc.display(); });
            }
            break;
        }

        case 7:
        {
            if (!analyzed)
            {
                cout << "Error: Run analysis first (option 3)\n";
            }
            else
            {
                cout << "Enter output file name: ";
                string filename;
                getline(cin, filename);
                analyzer.saveResults(filename);
            }
            break;
        }

        case 8:
        {
            createSampleData();
            break;
        }

        case 9:
        {
            // Complete automated analysis
            cout << "\nRunning complete analysis with sample data...\n\n";
            createSampleData();

            if (analyzer.loadKeywords("data/keywords.txt") &&
                analyzer.scanDirectory("data/textfiles"))
            {
                analyzer.analyzeKeywords();
                analyzer.displayResults();
                analyzer.saveResults("keyword_results.csv");
                analyzed = true;
                keywordsLoaded = true;
                filesScanned = true;
            }
            break;
        }

        case 0:
        {
            cout << "Thank you for using Keyword Frequency Analyzer!\n";
            return 0;
        }

        default:
        {
            cout << "Invalid choice. Try again.\n";
        }
        }
    }

    return 0;
}
