#include <cstdlib>
#include <iostream>
#include <string>
#include "hello/greet.hpp"

static int expect_eq(const std::string& got, const std::string& expected, const char* msg) {
    if (got != expected) {
        std::cerr << "FAILED: " << msg << "\n"
                  << "  got:      " << got << "\n"
                  << "  expected: " << expected << "\n";
        return 1;
    }
    return 0;
}

int main() {
    int fails = 0;

    fails += expect_eq(hello::greet("Laura"), "Hello, Laura!", "greet(name)");
    fails += expect_eq(hello::greet(""), "Hello, world!", "greet(empty)");

    if (fails == 0) {
        std::cout << "All tests passed.\n";
        return 0;
    }
    return 1;
}
