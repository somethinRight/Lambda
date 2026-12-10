#include <iostream>
#include "lambda/core.hpp"

int main() {
    std::cout << "Lambda version: " << lambda::version() << std::endl;
    return 0;
}