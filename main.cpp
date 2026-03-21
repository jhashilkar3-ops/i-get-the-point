#include <iostream>
#include <iomanip>
#include "src/point.hpp"

int main() {
    std::cout << std::fixed << std::setprecision(3);

    Point p1(3.2, 9.8);
    Point p2(5.5, -1.2);

    std::cout << "===== Core Operators =====\n";
    std::cout << "p1 = " << p1 << "\n";
    std::cout << "p2 = " << p2 << "\n\n";

    std::cout << "Distance (p1 - p2)  : " << (p1 - p2) << "\n";   // ~11.238

    std::cout << "Equality (p1 == p2) : " << (p1 == p2) << "\n";  // 0 (false)

    std::cout << "Inequality (p1 != p2): " << (p1 != p2) << "\n"; // 1 (true)

    std::cout << "Midpoint (p1 / p2)  : " << (p1 / p2) << "\n\n"; // (4.35, 4.3)

    std::cout << "===== Equality Edge Cases =====\n";
    Point p3(3.2, 9.8);   // same as p1
    std::cout << "p3 = " << p3 << "  (same co-ords as p1)\n";
    std::cout << "p1 == p3 : " << (p1 == p3) << "\n";  // 1 (true)
    std::cout << "p1 != p3 : " << (p1 != p3) << "\n\n"; // 0 (false)

    std::cout << "===== Multiplication by a Constant =====\n";
    Point p(3.2, 9.8);
    std::cout << "p        = " << p       << "\n";
    std::cout << "p * 2    = " << (p * 2)    << "\n";
    std::cout << "p * 2.0  = " << (p * 2.0)  << "\n";
    std::cout << "p * -3   = " << (p * -3)   << "\n";
    std::cout << "p * 0.5f = " << (p * 0.5f) << "\n\n";

    std::cout << "===== Array Indexing =====\n";
    double my_x = p['x'];
    double my_y = p['y'];
    std::cout << "p['x'] = " << my_x << "\n";  // 3.2
    std::cout << "p['y'] = " << my_y << "\n\n"; // 9.8

    std::cout << "===== Invalid Axis (should throw) =====\n";
    try {
        double bad = p['z'];
        (void)bad;
    } catch (const std::invalid_argument& e) {
        std::cout << "Caught exception: " << e.what() << "\n\n";
    }

    return 0;
}