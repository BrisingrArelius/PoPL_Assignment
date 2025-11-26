#!/bin/bash

# Build script for Assignment 2: Functional-OO Programming
# Author: Assignment 2 Team
# Date: November 2025

echo "======================================"
echo "Building Assignment 2 - Functional-OO"
echo "======================================"
echo ""

# Create build directory
mkdir -p build

# Compiler settings
CXX=g++
CXXFLAGS="-std=c++17 -Wall -Wextra -O2"

# Build tests for FunctionalList
echo "[1/3] Building FunctionalList tests..."
$CXX $CXXFLAGS tests/test_functional.cpp -o build/test_functional
if [ $? -eq 0 ]; then
    echo "✓ FunctionalList tests compiled successfully"
else
    echo "✗ Failed to compile FunctionalList tests"
    exit 1
fi

# Build original tests
echo ""
echo "[2/3] Building original data structure tests..."
$CXX $CXXFLAGS tests/test_all.cpp -o build/test_all
if [ $? -eq 0 ]; then
    echo "✓ Original tests compiled successfully"
else
    echo "✗ Failed to compile original tests"
    exit 1
fi

# Build Grade Analyzer
echo ""
echo "[3/4] Building Grade Analyzer application..."
$CXX $CXXFLAGS examples/grade_analyzer.cpp -o build/grade_analyzer
if [ $? -eq 0 ]; then
    echo "✓ Grade Analyzer compiled successfully"
else
    echo "✗ Failed to compile Grade Analyzer"
    exit 1
fi

# Build Demo
echo ""
echo "[4/5] Building demonstration program..."
$CXX $CXXFLAGS examples/demo.cpp -o build/demo
if [ $? -eq 0 ]; then
    echo "✓ Demo program compiled successfully"
else
    echo "✗ Failed to compile demo program"
    exit 1
fi

# Build Stream Demo
echo ""
echo "[5/6] Building stream processing demo..."
$CXX $CXXFLAGS examples/stream_demo.cpp -o build/stream_demo
if [ $? -eq 0 ]; then
    echo "✓ Stream demo compiled successfully"
else
    echo "✗ Failed to compile stream demo"
    exit 1
fi

# Build Keyword Analyzer (ASSIGNMENT SPECIFICATION EXAMPLE)
echo ""
echo "[6/6] Building keyword frequency analyzer (ASSIGNMENT SPEC USE CASE)..."
$CXX $CXXFLAGS examples/keyword_analyzer.cpp -o build/keyword_analyzer
if [ $? -eq 0 ]; then
    echo "✓ Keyword Analyzer compiled successfully"
else
    echo "✗ Failed to compile keyword analyzer"
    exit 1
fi

echo ""
echo "======================================"
echo "Build completed successfully!"
echo "======================================"
echo ""
echo "Available executables:"
echo "  - build/test_functional    (FunctionalList unit tests)"
echo "  - build/test_all          (Original data structure tests)"
echo "  - build/grade_analyzer    (Grade Analyzer application)"
echo "  - build/demo              (Comprehensive demonstrations)"
echo "  - build/stream_demo       (Stream & network processing)"
echo "  - build/keyword_analyzer  (Keyword frequency - ASSIGNMENT SPEC)"
echo ""
echo "To run:"
echo "  ./build/test_functional"
echo "  ./build/test_all"
echo "  ./build/grade_analyzer data/students.csv"
echo "  ./build/demo"
echo "  ./build/stream_demo"
echo "  ./build/keyword_analyzer data/keywords.txt data/textfiles"
echo "  # Or run keyword_analyzer interactively: ./build/keyword_analyzer"
echo ""
