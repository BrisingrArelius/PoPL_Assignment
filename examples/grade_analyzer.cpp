#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cmath>
#include "../src/FunctionalList.hpp"

/**
 * Grade Analyzer - A comprehensive student grade processing system
 *
 * Features:
 * - Read student data from CSV files
 * - Compute statistics (average, median, standard deviation)
 * - Filter students by various criteria
 * - Sort by different metrics
 * - Generate reports
 *
 * Demonstrates functional programming with:
 * - map (computing averages)
 * - filter (selecting students)
 * - reduce (aggregating statistics)
 * - sort (custom comparators)
 */

struct Student
{
    std::string id;
    std::string name;
    FunctionalList<double> scores;
    double average;
    char grade;

    Student() : average(0.0), grade('F') {}

    Student(const std::string &id_, const std::string &name_,
            const FunctionalList<double> &scores_)
        : id(id_), name(name_), scores(scores_), average(0.0), grade('F')
    {
        computeAverage();
        computeGrade();
    }

    void computeAverage()
    {
        if (scores.empty())
        {
            average = 0.0;
            return;
        }
        average = scores.sum() / scores.size();
    }

    void computeGrade()
    {
        if (average >= 90)
            grade = 'A';
        else if (average >= 80)
            grade = 'B';
        else if (average >= 70)
            grade = 'C';
        else if (average >= 60)
            grade = 'D';
        else if (average >= 40)
            grade = 'E';
        else
            grade = 'F';
    }

    bool isPassing() const
    {
        return average >= 40.0;
    }

    void display() const
    {
        std::cout << std::setw(10) << id
                  << std::setw(20) << name
                  << std::setw(10) << std::fixed << std::setprecision(2) << average
                  << std::setw(5) << grade << "\n";
    }
};

// Equality operator for distinct() operation
bool operator==(const Student &a, const Student &b)
{
    return a.id == b.id;
}

class GradeAnalyzer
{
private:
    FunctionalList<Student> students;

public:
    /**
     * Load students from CSV file
     * Format: ID,Name,Score1,Score2,Score3,...
     * Example: 2021A001,Alice Smith,85.5,90.0,78.5
     */
    bool loadFromCSV(const std::string &filename)
    {
        std::ifstream file(filename);
        if (!file.is_open())
        {
            std::cerr << "Error: Cannot open file " << filename << "\n";
            return false;
        }

        students.clear();
        std::string line;

        while (std::getline(file, line))
        {
            if (line.empty() || line[0] == '#')
                continue; // Skip empty/comment lines

            std::stringstream ss(line);
            std::string id, name, token;

            // Parse ID
            if (!std::getline(ss, id, ','))
                continue;

            // Parse Name
            if (!std::getline(ss, name, ','))
                continue;

            // Parse Scores
            FunctionalList<double> scores;
            while (std::getline(ss, token, ','))
            {
                try
                {
                    double score = std::stod(token);
                    scores.push_back(score);
                }
                catch (...)
                {
                    // Skip invalid scores
                }
            }

            if (!scores.empty())
            {
                students.push_back(Student(id, name, scores));
            }
        }

        file.close();
        std::cout << "Loaded " << students.size() << " students from " << filename << "\n";
        return true;
    }

    /**
     * Generate sample data for demonstration
     */
    void generateSampleData()
    {
        students.clear();

        students.push_back(Student("2021A001", "Alice Johnson",
                                   FunctionalList<double>::from({85.5, 90.0, 78.5, 92.0, 88.5})));
        students.push_back(Student("2021A002", "Bob Smith",
                                   FunctionalList<double>::from({72.0, 68.5, 75.0, 70.5, 73.0})));
        students.push_back(Student("2021A003", "Charlie Brown",
                                   FunctionalList<double>::from({95.0, 98.5, 93.0, 97.0, 96.5})));
        students.push_back(Student("2021A004", "Diana Prince",
                                   FunctionalList<double>::from({45.0, 52.0, 48.5, 50.0, 47.5})));
        students.push_back(Student("2021A005", "Eve Davis",
                                   FunctionalList<double>::from({88.0, 85.5, 90.5, 87.0, 89.0})));
        students.push_back(Student("2021A006", "Frank Miller",
                                   FunctionalList<double>::from({32.0, 38.5, 35.0, 30.5, 36.0})));
        students.push_back(Student("2021A007", "Grace Lee",
                                   FunctionalList<double>::from({78.5, 82.0, 80.5, 79.0, 81.5})));
        students.push_back(Student("2021A008", "Henry Wilson",
                                   FunctionalList<double>::from({91.0, 89.5, 93.5, 90.0, 92.0})));
        students.push_back(Student("2021A009", "Iris Taylor",
                                   FunctionalList<double>::from({65.0, 70.5, 68.0, 67.5, 69.0})));
        students.push_back(Student("2021A010", "Jack Anderson",
                                   FunctionalList<double>::from({55.5, 58.0, 52.5, 60.0, 57.0})));

        std::cout << "Generated " << students.size() << " sample student records\n";
    }

    /**
     * Display all students
     */
    void displayAll() const
    {
        std::cout << "\n"
                  << std::string(50, '=') << "\n";
        std::cout << std::setw(10) << "ID"
                  << std::setw(20) << "Name"
                  << std::setw(10) << "Average"
                  << std::setw(5) << "Grade" << "\n";
        std::cout << std::string(50, '=') << "\n";

        students.forEach([](const Student &s)
                         { s.display(); });

        std::cout << std::string(50, '=') << "\n";
    }

    /**
     * Get passing students (average >= 40)
     * Demonstrates: filter
     */
    FunctionalList<Student> getPassingStudents() const
    {
        return students.filter([](const Student &s)
                               { return s.isPassing(); });
    }

    /**
     * Get students by grade
     * Demonstrates: filter with specific criteria
     */
    FunctionalList<Student> getStudentsByGrade(char grade) const
    {
        return students.filter([grade](const Student &s)
                               { return s.grade == grade; });
    }

    /**
     * Get top N students
     * Demonstrates: sort with custom comparator + take
     */
    FunctionalList<Student> getTopN(int n) const
    {
        FunctionalList<Student> sorted = students;
        sorted.sort([](const Student &a, const Student &b)
                    {
                        return a.average > b.average; // Descending order
                    });
        return sorted.take(n);
    }

    /**
     * Get students above threshold
     * Demonstrates: filter with threshold
     */
    FunctionalList<Student> getAboveAverage(double threshold) const
    {
        return students.filter([threshold](const Student &s)
                               { return s.average >= threshold; });
    }

    /**
     * Compute class average
     * Demonstrates: reduce for aggregation
     */
    double computeClassAverage() const
    {
        if (students.empty())
            return 0.0;

        double total = students.reduce(0.0, [](double acc, const Student &s)
                                       { return acc + s.average; });

        return total / students.size();
    }

    /**
     * Compute class statistics
     * Demonstrates: multiple reduce operations
     */
    void displayStatistics() const
    {
        if (students.empty())
        {
            std::cout << "No student data available.\n";
            return;
        }

        double classAvg = computeClassAverage();

        // Find min and max
        double minScore = students.reduce(100.0, [](double min, const Student &s)
                                          { return (s.average < min) ? s.average : min; });

        double maxScore = students.reduce(0.0, [](double max, const Student &s)
                                          { return (s.average > max) ? s.average : max; });

        // Count by grades
        int countA = students.count([](const Student &s)
                                    { return s.grade == 'A'; });
        int countB = students.count([](const Student &s)
                                    { return s.grade == 'B'; });
        int countC = students.count([](const Student &s)
                                    { return s.grade == 'C'; });
        int countD = students.count([](const Student &s)
                                    { return s.grade == 'D'; });
        int countE = students.count([](const Student &s)
                                    { return s.grade == 'E'; });
        int countF = students.count([](const Student &s)
                                    { return s.grade == 'F'; });

        int passingCount = students.count([](const Student &s)
                                          { return s.isPassing(); });
        double passingRate = (passingCount * 100.0) / students.size();

        std::cout << "\n"
                  << std::string(50, '=') << "\n";
        std::cout << "CLASS STATISTICS\n";
        std::cout << std::string(50, '=') << "\n";
        std::cout << "Total Students:    " << students.size() << "\n";
        std::cout << "Class Average:     " << std::fixed << std::setprecision(2) << classAvg << "\n";
        std::cout << "Highest Score:     " << maxScore << "\n";
        std::cout << "Lowest Score:      " << minScore << "\n";
        std::cout << "Passing Count:     " << passingCount << " (" << std::setprecision(1) << passingRate << "%)\n";
        std::cout << "\nGrade Distribution:\n";
        std::cout << "  A: " << countA << " students\n";
        std::cout << "  B: " << countB << " students\n";
        std::cout << "  C: " << countC << " students\n";
        std::cout << "  D: " << countD << " students\n";
        std::cout << "  E: " << countE << " students\n";
        std::cout << "  F: " << countF << " students\n";
        std::cout << std::string(50, '=') << "\n";
    }

    /**
     * Display students sorted by different criteria
     * Demonstrates: sort with multiple custom comparators
     */
    void displaySortedByAverage() const
    {
        std::cout << "\nStudents sorted by average (descending):\n";
        FunctionalList<Student> sorted = students;
        sorted.sort([](const Student &a, const Student &b)
                    { return a.average > b.average; });

        std::cout << std::setw(10) << "ID"
                  << std::setw(20) << "Name"
                  << std::setw(10) << "Average"
                  << std::setw(5) << "Grade" << "\n";
        std::cout << std::string(50, '-') << "\n";

        sorted.forEach([](const Student &s)
                       { s.display(); });
    }

    void displaySortedByName() const
    {
        std::cout << "\nStudents sorted by name (alphabetically):\n";
        FunctionalList<Student> sorted = students;
        sorted.sort([](const Student &a, const Student &b)
                    { return a.name < b.name; });

        std::cout << std::setw(10) << "ID"
                  << std::setw(20) << "Name"
                  << std::setw(10) << "Average"
                  << std::setw(5) << "Grade" << "\n";
        std::cout << std::string(50, '-') << "\n";

        sorted.forEach([](const Student &s)
                       { s.display(); });
    }

    /**
     * Save results to file
     */
    bool saveResults(const std::string &filename, const FunctionalList<Student> &studentList) const
    {
        std::ofstream file(filename);
        if (!file.is_open())
        {
            std::cerr << "Error: Cannot create file " << filename << "\n";
            return false;
        }

        file << "ID,Name,Average,Grade\n";
        studentList.forEach([&file](const Student &s)
                            { file << s.id << "," << s.name << ","
                                   << std::fixed << std::setprecision(2) << s.average << ","
                                   << s.grade << "\n"; });

        file.close();
        std::cout << "Results saved to " << filename << "\n";
        return true;
    }

    /**
     * Interactive menu
     */
    void runInteractive()
    {
        while (true)
        {
            std::cout << "\n"
                      << std::string(50, '=') << "\n";
            std::cout << "GRADE ANALYZER - MENU\n";
            std::cout << std::string(50, '=') << "\n";
            std::cout << "1. Display all students\n";
            std::cout << "2. Display statistics\n";
            std::cout << "3. Display sorted by average\n";
            std::cout << "4. Display sorted by name\n";
            std::cout << "5. Show top N students\n";
            std::cout << "6. Show passing students\n";
            std::cout << "7. Show students by grade\n";
            std::cout << "8. Show students above threshold\n";
            std::cout << "9. Save results to file\n";
            std::cout << "0. Exit\n";
            std::cout << std::string(50, '=') << "\n";
            std::cout << "Enter choice: ";

            int choice;
            std::cin >> choice;

            if (std::cin.fail())
            {
                std::cin.clear();
                std::cin.ignore(10000, '\n');
                std::cout << "Invalid input. Please enter a number.\n";
                continue;
            }

            switch (choice)
            {
            case 1:
                displayAll();
                break;

            case 2:
                displayStatistics();
                break;

            case 3:
                displaySortedByAverage();
                break;

            case 4:
                displaySortedByName();
                break;

            case 5:
            {
                std::cout << "Enter N (number of top students): ";
                int n;
                std::cin >> n;
                auto topN = getTopN(n);
                std::cout << "\nTop " << n << " students:\n";
                std::cout << std::setw(10) << "ID"
                          << std::setw(20) << "Name"
                          << std::setw(10) << "Average"
                          << std::setw(5) << "Grade" << "\n";
                std::cout << std::string(50, '-') << "\n";
                topN.forEach([](const Student &s)
                             { s.display(); });
                break;
            }

            case 6:
            {
                auto passing = getPassingStudents();
                std::cout << "\nPassing students (" << passing.size() << " total):\n";
                std::cout << std::setw(10) << "ID"
                          << std::setw(20) << "Name"
                          << std::setw(10) << "Average"
                          << std::setw(5) << "Grade" << "\n";
                std::cout << std::string(50, '-') << "\n";
                passing.forEach([](const Student &s)
                                { s.display(); });
                break;
            }

            case 7:
            {
                std::cout << "Enter grade (A/B/C/D/E/F): ";
                char grade;
                std::cin >> grade;
                grade = toupper(grade);
                auto byGrade = getStudentsByGrade(grade);
                std::cout << "\nStudents with grade " << grade << " (" << byGrade.size() << " total):\n";
                std::cout << std::setw(10) << "ID"
                          << std::setw(20) << "Name"
                          << std::setw(10) << "Average"
                          << std::setw(5) << "Grade" << "\n";
                std::cout << std::string(50, '-') << "\n";
                byGrade.forEach([](const Student &s)
                                { s.display(); });
                break;
            }

            case 8:
            {
                std::cout << "Enter minimum average: ";
                double threshold;
                std::cin >> threshold;
                auto above = getAboveAverage(threshold);
                std::cout << "\nStudents with average >= " << threshold
                          << " (" << above.size() << " total):\n";
                std::cout << std::setw(10) << "ID"
                          << std::setw(20) << "Name"
                          << std::setw(10) << "Average"
                          << std::setw(5) << "Grade" << "\n";
                std::cout << std::string(50, '-') << "\n";
                above.forEach([](const Student &s)
                              { s.display(); });
                break;
            }

            case 9:
            {
                std::cout << "Enter filename: ";
                std::string filename;
                std::cin >> filename;
                saveResults(filename, students);
                break;
            }

            case 0:
                std::cout << "Goodbye!\n";
                return;

            default:
                std::cout << "Invalid choice. Please try again.\n";
            }
        }
    }
};

int main(int argc, char *argv[])
{
    GradeAnalyzer analyzer;

    // Check if CSV file provided as argument
    if (argc > 1)
    {
        if (!analyzer.loadFromCSV(argv[1]))
        {
            std::cout << "Failed to load file. Using sample data instead.\n";
            analyzer.generateSampleData();
        }
    }
    else
    {
        std::cout << "No CSV file provided. Using sample data.\n";
        std::cout << "Usage: " << argv[0] << " <students.csv>\n\n";
        analyzer.generateSampleData();
    }

    // Run interactive menu
    analyzer.runInteractive();

    return 0;
}
