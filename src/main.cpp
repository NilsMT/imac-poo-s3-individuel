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

    std::cout << v1 << "\n";
    std::cout << v2 << "\n";

    std::cout << "q(f1,v1): " << f1.quality_measure(v1) << "\n";
    std::cout << "q(f2,v1): " << f2.quality_measure(v1) << "\n";
    std::cout << "q(f3,v1): " << f3.quality_measure(v1) << "\n";
    std::cout << "q(f1,v2): " << f1.quality_measure(v2) << "\n";
    std::cout << "q(f2,v2): " << f2.quality_measure(v2) << "\n";
    std::cout << "q(f3,v2): " << f3.quality_measure(v2) << "\n";

    std::cout << "qn(f1,v1): " << f1.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f2,v1): " << f2.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f3,v1): " << f3.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(f1,v2): " << f1.normalized_quality_measure(v2) << "\n";
    std::cout << "qn(f2,v2): " << f2.normalized_quality_measure(v2) << "\n";
    std::cout << "qn(f3,v2): " << f3.normalized_quality_measure(v2) << "\n";

    return 0;
}