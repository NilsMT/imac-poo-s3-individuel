#pragma once
#include "Frame.hpp"

#include <algorithm>
#include <numeric>

template <int n>
class PrimitiveFrame : public Frame<int, n>
{
public:
    using Base = Frame<int, n>;
    using Vec = typename Base::Vec;

    unsigned int val_max;

    /////////////////////
    // constructor + destructor
    /////////////////////

    PrimitiveFrame(unsigned int _val_max) : Base(), val_max(_val_max)
    {
    }

    PrimitiveFrame(unsigned int _val_max, const Base &f) : Base(), val_max(_val_max)
    {
        for (const Vec &v : f.data)
        {
            add(v);
        }
    }

    /////////////////////
    // methods
    /////////////////////

    // add method
    void add(const Vec &v)
    {
        Vec p(v);
        turn_primitive(p);

        bool is_null = true;
        for (size_t i = 0; i < p.size(); ++i)
        {
            if (p[i] != 0)
            {
                is_null = false;
            }
            if ((unsigned int)(std::abs(p[i])) > val_max)
            {
                throw AddPrimitiveFrameException("PrimitiveFrame::add : coordinate exceeds val_max");
            }
        }

        if (is_null)
        {
            throw AddFrameException("PrimitiveFrame::add : null vector not allowed");
        }

        Base::add(p);
    }
};

void turn_primitive(std::vector<int> &v)
{
    int g = 0;
    for (int x : v)
    {
        g = std::gcd(g, x);
    }

    if (g == 0)
    {
        return;
    }

    for (int &x : v)
    {
        x /= g;
    }
}

// tiny overload for my frame elements
void turn_primitive(VectorT<int> &v)
{
    turn_primitive(v.data);
}