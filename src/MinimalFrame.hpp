#pragma once

#include "Frame.hpp"

#include <algorithm>

template <typename T, int n>
class MinimalFrame : public Frame<T, n>
{
public:
    using Base = Frame<T, n>;
    using Vec = typename Base::Vec;

    using Base::Base; // inherit Frame's constructors

    /////////////////////
    // constructor + destructor
    /////////////////////

    MinimalFrame(const Base &f)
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
        if (v.size() != static_cast<size_t>(n))
        {
            throw AddFrameException("Frame::add : vector of wrong dimension");
        }

        if (std::find(this->data.begin(), this->data.end(), v) != this->data.end())
        {
            return; // premature end because it already exist
        }

        this->data.push_back(v);
    }
};