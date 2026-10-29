// Based on VectorD.hpp
#pragma once

#include "Exception.hpp"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iostream>
#include <vector>

template <typename T>
class VectorT
{
public:
    std::vector<T> data;

    // Constructor from a size
    VectorT(const std::size_t size) : data(size)
    {
    }

    // Constructor from a size that fills the vector with a constant
    VectorT(const std::size_t size, const T &value) : data(size, value)
    {
    }

    // Copy constructor
    VectorT(const VectorT &v) : data(v.data)
    {
    }

    // List constructor
    VectorT(std::initializer_list<T> values) : data(values)
    {
    }

    // Destructor
    ~VectorT() = default;

    // Returns the size of a vector
    std::size_t size() const { return data.size(); }

    // Affectation operator
    VectorT &operator=(const VectorT &v)
    {
        if (&v == this)
            return *this;

        data = v.data;

        return *this;
    }

    // Access the ith element of a vector
    T &operator[](const size_t &i)
    {
        return data[i];
    }

    // Access the ith element of a vector (const version)
    const T &operator[](const size_t &i) const
    {
        return data[i];
    }

    // Overloaded + operator
    // Requires same-length vectors
    VectorT operator+(const VectorT &v) const
    {
        if (v.size() != size())
            throw Exception("VectorT::operator+ : operand with incompatible size");

        VectorT result(size());
        std::transform(data.begin(), data.end(), v.data.begin(), result.data.begin(), std::plus<T>());

        return result;
    }

    // Overloaded binary - operator
    // Requires same-length vectors
    VectorT operator-(const VectorT &v) const
    {
        if (v.size() != size())
            throw Exception("VectorT::operator- : operand with incompatible size");

        VectorT result(size());
        std::transform(data.begin(), data.end(), v.data.begin(), result.data.begin(), std::minus<T>());

        return result;
    }

    // Overloaded unary - operator
    VectorT operator-() const
    {
        VectorT result(size());
        for (std::size_t i = 0; i < size(); ++i)
            result[i] = -data[i];

        return result;
    }

    // Overloaded * operator (multiplication by a scalar)
    VectorT operator*(const T &value) const
    {
        VectorT result(*this);
        for (std::size_t i = 0; i < size(); ++i)
            result[i] *= value;

        return result;
    }

    // Euclidean norm of a vector
    double norm() const
    {
        return std::sqrt(static_cast<double>(dot(*this)));
    }

    // Inner product between two vectors
    T dot(const VectorT &v) const
    {
        if (v.size() != size())
            throw Exception("VectorT::dot : vectors of incompatible size");

        T result = T();
        for (std::size_t i = 0; i < size(); ++i)
            result += data[i] * v[i];

        return result;
    }

    // Display contents of a vector
    void display() const
    {
        for (std::size_t i = 0; i < data.size(); ++i)
            std::cout << data[i] << " ";
        std::cout << std::endl;
    }

    // External multiplication of a vector by a value
    friend VectorT operator*(const T &value, const VectorT &vec)
    {
        return vec * value;
    }

    // Overloaded << operator
    friend std::ostream &operator<<(std::ostream &stream, const VectorT &v)
    {
        if (v.size() == 0)
        {
            stream << "(empty)";
            return stream;
        }

        stream << "(";
        for (std::size_t i = 0; i + 1 < v.size(); ++i)
            stream << v[i] << ", ";

        stream << v[v.size() - 1] << ")";

        return stream;
    }
};
