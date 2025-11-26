#pragma once
#include "FunctionalList.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>

using namespace std;

/**
 * StreamReader - Utility for reading data from various stream sources
 * Supports: files, stdin, network streams (simplified)
 */
class StreamReader {
public:
    /**
     * Read lines from a file stream
     */
    static FunctionalList<string> readLinesFromFile(const string& filename) {
        FunctionalList<string> lines;
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << "\n";
            return lines;
        }
        
        string line;
        while (getline(file, line)) {
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
        
        file.close();
        return lines;
    }
    
    /**
     * Read lines from standard input (network stream, pipe, or console)
     * Reads until EOF (Ctrl+D on Linux, Ctrl+Z on Windows)
     */
    static FunctionalList<string> readLinesFromStdin() {
        FunctionalList<string> lines;
        string line;
        
        cout << "Reading from stdin (press Ctrl+D when done):\n";
        while (getline(cin, line)) {
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
        
        return lines;
    }
    
    /**
     * Read words from a file stream
     */
    static FunctionalList<string> readWordsFromFile(const string& filename) {
        FunctionalList<string> words;
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << "\n";
            return words;
        }
        
        string word;
        while (file >> word) {
            words.push_back(word);
        }
        
        file.close();
        return words;
    }
    
    /**
     * Read numbers from a file stream
     */
    template<typename T>
    static FunctionalList<T> readNumbersFromFile(const string& filename) {
        FunctionalList<T> numbers;
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << "\n";
            return numbers;
        }
        
        T num;
        while (file >> num) {
            numbers.push_back(num);
        }
        
        file.close();
        return numbers;
    }
    
    /**
     * Read numbers from stdin stream
     */
    template<typename T>
    static FunctionalList<T> readNumbersFromStdin() {
        FunctionalList<T> numbers;
        T num;
        
        cout << "Enter numbers (press Ctrl+D when done):\n";
        while (cin >> num) {
            numbers.push_back(num);
        }
        
        return numbers;
    }
    
    /**
     * Read from any input stream (generic)
     */
    static FunctionalList<string> readLinesFromStream(istream& stream) {
        FunctionalList<string> lines;
        string line;
        
        while (getline(stream, line)) {
            if (!line.empty()) {
                lines.push_back(line);
            }
        }
        
        return lines;
    }
    
    /**
     * Simulate reading from network stream (using stringstream)
     * In production, this would use sockets or HTTP client
     */
    static FunctionalList<string> readFromNetworkSimulation(const string& data) {
        istringstream stream(data);
        return readLinesFromStream(stream);
    }
    
    /**
     * Read CSV data and split by delimiter
     */
    static FunctionalList<FunctionalList<string>> readCSV(const string& filename, char delimiter = ',') {
        FunctionalList<FunctionalList<string>> rows;
        ifstream file(filename);
        
        if (!file.is_open()) {
            cerr << "Error: Cannot open file " << filename << "\n";
            return rows;
        }
        
        string line;
        while (getline(file, line)) {
            if (line.empty() || line[0] == '#') continue;
            
            FunctionalList<string> row;
            istringstream ss(line);
            string cell;
            
            while (getline(ss, cell, delimiter)) {
                row.push_back(cell);
            }
            
            if (row.size() > 0) {
                rows.push_back(row);
            }
        }
        
        file.close();
        return rows;
    }
};
