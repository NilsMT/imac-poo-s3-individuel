#pragma once
#include "VectorD.hpp"
#include "Exception.hpp"
#include <complex>
#include <cassert>
#include <algorithm>
#include <limits>

class Frame3D
{
public:
    std::vector<VectorD> data;

    /////////////////////
    // constructor + destructor
    /////////////////////

    Frame3D() = default;

    Frame3D(const Frame3D &other) = default;

    Frame3D(std::vector<VectorD> _data)
    {
        // check for nulls
        for (const VectorD &v : _data)
        {
            assert(v.norm() != 0.0 && "Frame3D::Frame3D : null vector not allowed");
            assert(v.size() == 3 && "Frame3D::Frame3D : trying to add a non 3D vector");
        }

        data = _data;
    };

    Frame3D(std::size_t size)
    {
        data.reserve(size);
    };

    Frame3D(std::initializer_list<VectorD> vectors)
    {
        for (const VectorD &v : vectors)
            add(v);
    }

    /////////////////////
    // operators
    /////////////////////

    // assignement operator
    Frame3D &operator=(const Frame3D &other)
    {
        if (this != &other)
            data = other.data;
        return *this;
    };

    // access operator
    const VectorD &operator[](const size_t &i) const
    {
        return data[i];
    }

    // plus operator
    Frame3D operator+(const Frame3D &v) const
    {
        Frame3D res(size() + v.size());                                // reserve space (2nd constructor)
        res.data.insert(res.data.end(), data.begin(), data.end());     // insert this into res
        res.data.insert(res.data.end(), v.data.begin(), v.data.end()); // insert v into res
        return res;
    }

    // << operator
    friend std::ostream &operator<<(std::ostream &stream, const Frame3D &f)
    {
        if (f.size() == 0)
        {
            stream << "{empty}";
            return stream;
        }

        stream << "{\n";
        for (unsigned int i = 0; i < f.size() - 1; ++i)
            stream << "\t" << f[i] << ",\n";

        stream << "\t" << f[f.size() - 1] << "\n}";

        return stream;
    };

    /////////////////////
    // methods
    /////////////////////

    // size method
    std::size_t size() const { return data.size(); };

    // add method
    void add(const VectorD &v)
    {
        assert(v.norm() != 0.0 && "Frame3D::add : null vector not allowed");
        assert(v.size() == 3 && "Frame3D::add : trying to add a non 3D vector");

        data.push_back(v);
    };

    // quality measure method
    double quality_measure(const VectorD &v)
    {
        double nv = v.norm();
        if (nv == 0.0)
            throw Exception("Frame3D::quality_measure : null vector");

        double best = -std::numeric_limits<double>::infinity(); // worst case : its like really fucking small
        for (const VectorD &d : data)
            best = std::max(best, d.dot(v) / (d.norm() * nv));

        return best;
    };

    // normalized quality measure method
    double normalized_quality_measure(const VectorD &v)
    {
        return quality_measure(v) / (double)(size());
    }
};
