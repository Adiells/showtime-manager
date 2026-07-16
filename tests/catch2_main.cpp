#include <catch2/catch_test_macros.hpp>

#include <exception>
#include <iostream>

int main() {
    int failures = 0;

    for (const auto& test : catch_shim::registry()) {
        try {
            test.function();
            std::cout << "[ OK ] " << test.name << '\n';
        } catch (const std::exception& error) {
            ++failures;
            std::cerr << "[FAIL] " << test.name << ": " << error.what() << '\n';
        }
    }

    if (failures == 0) {
        std::cout << "All tests passed (" << catch_shim::registry().size() << " test cases)\n";
        return 0;
    }

    std::cerr << failures << " test case(s) failed\n";
    return 1;
}
