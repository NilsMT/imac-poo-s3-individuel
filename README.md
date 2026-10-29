# Part 1

`main.cpp`

```cpp
#include "Frame3D.hpp"
#include <iostream>

int main()
{
    Frame3D f1 = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};
    Frame3D f2 = {{1, 0, 0}, {0, 1, 0}, {0, 0, 1}, {-1 / sqrt(3), -1 / sqrt(3), -1 / sqrt(3)}};
    Frame3D f3 = f1 + f2;

    // test
    VectorD v1 = {{1 / sqrt(3), 1 / sqrt(3), 1 / sqrt(3)}};
    VectorD v2 = {{1 - (1 / sqrt(3)), -1 / sqrt(3), -1 / sqrt(3)}};

    std::cout << "q(f1,v1): " << f1.quality_measure(v1) << "\n";
    std::cout << "q(f2,v1): " << f2.quality_measure(v1) << "\n";
    std::cout << "q(f3,v1): " << f3.quality_measure(v1) << "\n";
    std::cout << "q(f1,v2): " << f1.quality_measure(v2) << "\n";
    std::cout << "q(f2,v2): " << f2.quality_measure(v2) << "\n";
    std::cout << "q(f3,v2): " << f3.quality_measure(v2) << "\n\n";

    std::cout << "qn(f1,v1): " << f1.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f2,v1): " << f2.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f3,v1): " << f3.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f1,v2): " << f1.normalized_quality_measure(v2) << "\n";
    std::cout << "qn(f2,v2): " << f2.normalized_quality_measure(v2) << "\n";
    std::cout << "qn(f3,v2): " << f3.normalized_quality_measure(v2) << "\n";

    return 0;
}
```

## Question h)

```
v1 = (0.57735, 0.57735, 0.57735)
v2 = (0.42265, -0.57735, -0.57735)

q(f1,v1): 0.57735
q(f2,v1): 0.57735
q(f3,v1): 0.57735
q(f1,v2): 0.627963
q(f2,v2): 0.459701
q(f3,v2): 0.627963

qn(f1,v1): 0.096225
qn(f2,v1): 0.144338
qn(f3,v1): 0.057735
qn(f1,v2): 0.104661
qn(f2,v2): 0.114925
qn(f3,v2): 0.0627963
```

The best frames for the two vectors are F1 and F3, by the way they both got the same values as F3 has F1's vectors.
As for the normalized quality, f2 does a better job because it is smaller in size, f2 is less affected by the normalization compared to the other two.

# Part 2

I'm at question `c` (not done)
