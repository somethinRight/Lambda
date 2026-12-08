#include <iostream>

#include "lambda/core.hpp"

int main() {
    std::cout << "Running core tests..." << std::endl;

    if(lambda::version() != 1) {
        std::cerr << "FAIL: Lambda core version test\n";
        return 1;
    }
    else {
        std::cout << "PASS: Lambda core version test\n";
    }

    return 0;
}