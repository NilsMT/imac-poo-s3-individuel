// ============================================================================
// Prog. Objet 1 - E4 IMAC
// Lab 06 (Exceptions)
//
// This file is heavily inspired from a similar lab in the 2025-2026
// edition of the course taught by Vincent Nozick.
// Current version: C. W. Royer, October 2026.
// ============================================================================
//
// Compilation:
// g++ -Wall -O2 -std=c++11 ex6_3.cpp VectorD.cpp -o ex6_3

#include "Exception.hpp"

#include <iostream>
#include <string>
#include <cmath>
#include <vector>
#include <cstdlib>
#include <initializer_list>
#include <fstream>
#include <algorithm>

// VectorD (essentially that of Labs 02 and 03)
class VectorD
{
public:
    std::vector<double> data;

    // Constructor from a size
    VectorD(const size_t size) : data(size)
    {
    }

    // Constructor from a size that fills the vector with a constant
    VectorD(const size_t size, const double &value) : data(size, value)
    {
    }

    // Copy constructor
    VectorD(const VectorD &v) : data(v.data)
    {
    }

    // List constructor
    VectorD(std::initializer_list<double> values) : data(values)
    {
    }

    // Destructor
    ~VectorD() = default;

    // Returns the size of a vector
    size_t size() const { return data.size(); }

    // Affectation operator
    VectorD &operator=(const VectorD &v)
    {
        if (&v == this)
        {
            return *this;
        }

        data = v.data;

        return *this;
    }

    // Access the ith element of a vector
    double &operator[](const size_t &i)
    {
        return data[i];
    }

    // Access the ith element of a vector (const version)
    const double &operator[](const size_t &i) const
    {
        return data[i];
    }

    // Overloaded + operator
    // Requires same-length vectors
    VectorD operator+(const VectorD &v) const
    {
        if (v.size() != this->size())
        {
            throw Exception("VectorD::operator+ : operand with incompatible size");
        }

        VectorD result(size());
        std::transform(data.begin(), data.begin() + size(), v.data.begin(), result.data.begin(), std::plus<double>());

        return result;
    }

    // Overloaded binary - operator
    // Requires same-length vectors
    VectorD operator-(const VectorD &v) const
    {
        if (v.size() != this->size())
        {
            throw Exception("VectorD::operator- : operand with incompatible size");
        }

        VectorD result(size());
        std::transform(data.begin(), data.begin() + size(), v.data.begin(), result.data.begin(), std::minus<double>());

        return result;
    }

    // Overloaded unary - operator
    VectorD operator-() const
    {
        VectorD result(size());
        for (size_t i = 0; i < size(); ++i)
        {
            result[i] = -data[i];
        }

        return result;
    }

    // Overloaded * operator (multiplication by a scalar)
    VectorD operator*(const double &value) const
    {
        VectorD result(*this);
        for (size_t i = 0; i < size(); ++i)
        {
            result[i] *= value;
        }

        return result;
    }

    // Euclidean norm of a vector
    double norm() const
    {
        return sqrt(this->dot(*this));
    }

    // Inner product between two vectors
    double dot(const VectorD &v) const
    {

        // NB: Using the function below builts in exceptions
        // return std::inner_product(data.begin(), data+size(), v.data.begin(),0.0);

        if (v.size() != this->size())
        {
            throw Exception("VectorD::dot : vectors of incompatible size");
        }

        double result = 0.0;
        for (size_t i = 0; i < size(); ++i)
        {
            result += data[i] * v[i];
        }

        return result;
    }

    // Display contents of a vector
    void display() const
    {
        for (size_t i = 0; i < data.size(); ++i)
        {
            std::cout << data[i] << " ";
        }
        std::cout << std::endl;
    }

    // External multiplication of a vector by a value
    friend VectorD operator*(const double value, const VectorD &vec)
    {
        return vec * value;
    }

    // Overloaded << operator
    friend std::ostream &operator<<(std::ostream &stream, const VectorD &v)
    {
        if (v.size() == 0)
        {
            stream << "(empty)";
            return stream;
        }

        stream << "(";
        for (unsigned int i = 0; i < v.size() - 1; ++i)
        {
            stream << v[i] << ", ";
        }

        stream << v[v.size() - 1] << ")";

        return stream;
    }
};
