#include "hello/greet.hpp"

namespace hello {

std::string greet(const std::string& name) {
    if (name.empty()) return "Hello, world!";
    return "Hello, " + name + "!";
}

} // namespace hello 
