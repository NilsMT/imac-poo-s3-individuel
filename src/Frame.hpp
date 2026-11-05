#pragma once

#include "Exception.hpp"
#include "VectorT.hpp"

#include <cassert>
#include <cstddef>
#include <initializer_list>
#include <iostream>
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
            add(v);
        }
    }

    Frame(size_t size)
    {
        data.reserve(size);
    }

    Frame(std::initializer_list<Vec> vectors)
    {
        for (const Vec &v : vectors)
        {
            add(v);
        }
    }

    /////////////////////
    // operators
    /////////////////////

    // assignement operator
    Frame &operator=(const Frame &other)
    {
        if (this != &other)
        {
            data = other.data;
        }
        return *this;
    }

    // access operator
    const Vec &operator[](const size_t &i) const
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
        for (size_t i = 0; i + 1 < f.size(); ++i)
        {
            stream << "\t" << f[i] << ",\n";
        }

        stream << "\t" << f[f.size() - 1] << "\n}\n";

        return stream;
    }

    /////////////////////
    // methods
    /////////////////////

    // size method
    size_t size() const { return data.size(); }

    // add method
    void add(const Vec &v)
    {
        if (v.size() != (size_t)(n))
        {
            throw AddFrameException("Frame::add : vector of wrong dimension");
        }

        data.push_back(v);
    }

    // quality measure method
    double quality_measure(const Vec &v) const
    {
        double best = 0.0;

        for (const Vec &d : data)
        {
            // may use an unsigned int instead
            size_t nb_inter = 0;
            size_t nb_union = 0;

            for (size_t i = 0; i < v.size(); ++i)
            {
                nb_union += (d[i] || v[i]);
                nb_inter += (d[i] && v[i]);
            }

            double score = (nb_union == 0) ? 1.0 : (double)(nb_inter) / nb_union;

            best = std::max(best, score);
        }

        return best;
    };

    // normalized quality measure method
    double normalized_quality_measure(const Vec &v) const
    {
        return quality_measure(v) / (double)(size());
    }
};
