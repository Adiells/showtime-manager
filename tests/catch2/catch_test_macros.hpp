#ifndef CATCH2_CATCH_TEST_MACROS_HPP
#define CATCH2_CATCH_TEST_MACROS_HPP

#include <functional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace catch_shim {

struct TestCase {
    std::string name;
    std::function<void()> function;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> function) {
        registry().push_back({name, std::move(function)});
    }
};

class AssertionFailure : public std::runtime_error {
public:
    explicit AssertionFailure(const std::string& message) : std::runtime_error(message) {}
};

inline void require(bool condition, const char* expression, const char* file, int line) {
    if (!condition) {
        std::ostringstream message;
        message << file << ":" << line << ": REQUIRE(" << expression << ") failed";
        throw AssertionFailure(message.str());
    }
}

} // namespace catch_shim

#define CATCH_SHIM_CONCAT_IMPL(left, right) left##right
#define CATCH_SHIM_CONCAT(left, right) CATCH_SHIM_CONCAT_IMPL(left, right)

#define TEST_CASE(name) \
    static void CATCH_SHIM_CONCAT(test_case_, __LINE__)(); \
    static const catch_shim::Registrar CATCH_SHIM_CONCAT(registrar_, __LINE__)(name, CATCH_SHIM_CONCAT(test_case_, __LINE__)); \
    static void CATCH_SHIM_CONCAT(test_case_, __LINE__)()

#define REQUIRE(expression) catch_shim::require(static_cast<bool>(expression), #expression, __FILE__, __LINE__)

#endif
