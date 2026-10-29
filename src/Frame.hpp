#pragma once

#include "Exception.hpp"
#include "VectorT.hpp"

#include <algorithm>
#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <vector>

template <typename T, int n>
class Frame
{
public:
    using Vec = VectorT<T>;

    std::vector<Vec> data;

    /////////////////////
    // constructor + destructor
    /////////////////////

    Frame() = default;

    Frame(const Frame &other) = default;

    Frame(std::vector<Vec> _data)
    {
        // check for nulls
        for (const Vec &v : _data)
        {
            assert(v.norm() != 0.0 && "Frame::Frame : null vector not allowed");
            assert(v.size() == static_cast<std::size_t>(n) && "Frame::Frame : vector of wrong dimension");
        }

        data = _data;
    }

    Frame(std::size_t size)
    {
        data.reserve(size);
    }

    Frame(std::initializer_list<Vec> vectors)
    {
        for (const Vec &v : vectors)
            add(v);
    }

    /////////////////////
    // operators
    /////////////////////

    // assignement operator
    Frame &operator=(const Frame &other)
    {
        if (this != &other)
            data = other.data;
        return *this;
    }

    // access operator
    const Vec &operator[](const std::size_t &i) const
    {
        return data[i];
    }

    // plus operator
    Frame operator+(const Frame &f) const
    {
        Frame res(size() + f.size());
        res.data.insert(res.data.end(), data.begin(), data.end());
        res.data.insert(res.data.end(), f.data.begin(), f.data.end());
        return res;
    }

    // << operator
    friend std::ostream &operator<<(std::ostream &stream, const Frame &f)
    {
        if (f.size() == 0)
        {
            stream << "{empty}";
            return stream;
        }

        stream << "{\n";
        for (std::size_t i = 0; i + 1 < f.size(); ++i)
            stream << "\t" << f[i] << ",\n";

        stream << "\t" << f[f.size() - 1] << "\n}";

        return stream;
    }

    /////////////////////
    // methods
    /////////////////////

    // size method
    std::size_t size() const { return data.size(); }

    // add method
    void add(const Vec &v)
    {
        assert(v.norm() != 0.0 && "Frame::add : null vector not allowed");
        assert(v.size() == static_cast<std::size_t>(n) && "Frame::add : vector of wrong dimension");

        data.push_back(v);
    }

    // quality measure method
    double quality_measure(const Vec &v) const
    {
        double nv = v.norm();
        if (nv == 0.0)
            throw Exception("Frame::quality_measure : null vector");

        double best = -std::numeric_limits<double>::infinity();
        for (const Vec &d : data)
            best = std::max(best, static_cast<double>(d.dot(v)) / (d.norm() * nv));

        return best;
    }

    // normalized quality measure method
    double normalized_quality_measure(const Vec &v) const
    {
        return quality_measure(v) / static_cast<double>(size());
    }
};
