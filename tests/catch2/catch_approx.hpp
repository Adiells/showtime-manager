#ifndef CATCH2_CATCH_APPROX_HPP
#define CATCH2_CATCH_APPROX_HPP

#include <cmath>

namespace Catch {

class Approx {
private:
    double target_;
    double epsilon_ = 0.000001;

public:
    explicit Approx(double target) : target_(target) {}

    friend bool operator==(double lhs, const Approx& rhs) {
        return std::fabs(lhs - rhs.target_) <= rhs.epsilon_;
    }

    friend bool operator==(const Approx& lhs, double rhs) {
        return rhs == lhs;
    }
};

} // namespace Catch

#endif
