#pragma once
#include <vector>
#include <iostream>

// needed this for linear algebra homework
class Matrix {
public:
    int rows, cols;
    std::vector<std::vector<int>> data;

    Matrix(int rows, int cols);
    Matrix add(const Matrix& other) const;
    Matrix multiply(const Matrix& other) const;
    Matrix transpose() const;
    void print() const;
};
