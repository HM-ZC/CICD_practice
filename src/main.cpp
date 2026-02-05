#include <iostream>
#include <string>
#include "hello/greet.hpp"

int main(int argc, char** argv) {
    std::string name;
    if (argc >= 2) name = argv[1];

    std::cout << hello::greet(name) << "\n";
    return 0;
}
