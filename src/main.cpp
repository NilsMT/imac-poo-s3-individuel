#include "Frame.hpp"
#include "MinimalFrame.hpp"
#include <iostream>

void myCode()
{
    using T = bool;
    const int n = 4;

    Frame<T, n> f1 = {{true, false, false, false}, {false, true, false, false}, {false, false, true, false}, {false, false, false, true}};
    Frame<T, n> f2 = {{true, false, true, false}, {false, true, false, true}};
    MinimalFrame<T, n> mf1(f1);
    MinimalFrame<T, n> mf2(f2);
    // test
    VectorT<T> v1 = {true, true, false, false};

    std::cout << "q(f1,v1): " << f1.quality_measure(v1) << "\n";
    std::cout << "q(f2,v1): " << f2.quality_measure(v1) << "\n";

    std::cout << "qn(mf1,v1): " << mf1.normalized_quality_measure(v1) << "\n";
    std::cout << "qn(mf2,v1): " << mf2.normalized_quality_measure(v1) << "\n";
}

int main()
{
    try
    {
        myCode();
    }
    catch (const AddFrameException &e)
    {
        std::cerr << e.what() << '\n';
        return 1;
    }

    return 0;
}