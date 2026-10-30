#include "PrimitiveFrame.hpp"
#include <iostream>
#include <numeric>

int main()
{
    const int n = 2;
    const int val_max = 3;

    // creating a frame from (-val_max, -n) to (val_max, n)
    // (-3,-2) -> (3,2)
    PrimitiveFrame<n> largest(val_max);
    for (int a = -val_max; a <= val_max; ++a)
    {
        for (int b = -val_max; b <= val_max; ++b)
        {
            if (std::gcd(a, b) == 1)
            {
                largest.add({a, b});
            }
        }
    }

    // f6
    PrimitiveFrame<n> f6(val_max, {{1, 0}, {-1, 0}, {0, 1}, {0, -1}});

    VectorT<int> v = {-2, 2};

    std::cout << largest;

    std::cout << "size(largest): " << largest.size() << "\n";
    std::cout << "q(largest,v):  " << largest.quality_measure(v) << "\n";
    std::cout << "qn(largest,v): " << largest.normalized_quality_measure(v) << "\n";
    std::cout << "q(f6,v):       " << f6.quality_measure(v) << "\n";
    std::cout << "qn(f6,v):      " << f6.normalized_quality_measure(v) << "\n";

    return 0;
}