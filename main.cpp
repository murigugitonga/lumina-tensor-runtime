#include "tensor.hpp"
#include <iostream>

int main() {
    // Create a matrix with 3 rows and 4 columns
    Tensor mat({3, 4});
    mat.fill_sequential();

    std::cout << "Original Matrix:\n";
    mat.print();

    // Access element at row 1, col 2 (0-indexed)
    // Formula: (1 * 4) + (2 * 1) = Flat Index 6
    std::cout << "\nValue at (1, 2): " << mat(1, 2) << "\n";

    return 0;
}
