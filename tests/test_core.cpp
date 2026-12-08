#include <cassert>
#include <iostream>

#include "lambda/core.hpp"

int main() {
    std::cout << "Running core tests..." << std::endl;

    assert(lambda::version() == 1); // Replace with the expected version number
    std::cout << "PASS: Lambda core version test\n";

    return 0;
}