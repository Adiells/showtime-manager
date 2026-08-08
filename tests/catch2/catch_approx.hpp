#ifndef CATCH2_CATCH_APPROX_HPP
#define CATCH2_CATCH_APPROX_HPP

#include <cmath>

namespace Catch {

// Shim para comparacao de ponto flutuante com tolerancia
class Approx {
    double value_;
    double epsilon_ = 0.00001;

public:
    explicit Approx(double value) : value_(value) {}

    friend bool operator==(double lhs, const Approx& rhs) {
        return std::fabs(lhs - rhs.value_) < rhs.epsilon_;
    }

    friend bool operator==(const Approx& lhs, double rhs) {
        return std::fabs(rhs - lhs.value_) < lhs.epsilon_;
    }
};

} // namespace Catch

#endif
