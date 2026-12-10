#include "lambda/math/determinism.hpp"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <iomanip>

using namespace lambda::math;

namespace
{
    int total = 0;
    int failed = 0;

    // Checks |actual - expected| < tolerance and prints one line either way.
    void check_near(
        const std::string& name,
        float actual,
        float expected,
        float tolerance = 0.00001F)
    {
        ++total;

        const float error = std::fabs(actual - expected);
        const bool ok = error < tolerance;

        if (!ok)
        {
            ++failed;
        }

        std::cout << (ok ? "[PASS] " : "[FAIL] ") << name
            << std::setprecision(9)
            << " | actual=" << actual
            << " expected=" << expected
            << " error=" << error
            << " tolerance=" << tolerance
            << '\n';
    }

    // Checks conditions such as NaN results.
    void check_true(const std::string& name, bool condition)
    {
        ++total;

        if (!condition)
        {
            ++failed;
        }

        std::cout << (condition ? "[PASS] " : "[FAIL] ")
            << name << '\n';
    }
}

int main()
{
    constexpr float pi = 3.14159265358979323846F;
    constexpr float half_pi = pi / 2.0F;

    // Basic values
    check_near("sin(0)", deterministic_sin(0.0F), 0.0F);
    check_near("cos(0)", deterministic_cos(0.0F), 1.0F);

    // Standard angles
    check_near("sin(pi/6)", deterministic_sin(pi / 6.0F), 0.5F);
    check_near("cos(pi/3)", deterministic_cos(pi / 3.0F), 0.5F);

    check_near("sin(pi/4)", deterministic_sin(pi / 4.0F),
        0.70710678F);

    check_near("cos(pi/4)", deterministic_cos(pi / 4.0F),
        0.70710678F);

    // Quadrant boundaries
    check_near("sin(pi/2)", deterministic_sin(half_pi), 1.0F);
    check_near("cos(pi/2)", deterministic_cos(half_pi),
        0.0F, 0.0001F);

    check_near("sin(-pi/2)", deterministic_sin(-half_pi), -1.0F);
    check_near("cos(-pi/2)", deterministic_cos(-half_pi),
        0.0F, 0.0001F);

    check_near("sin(pi)", deterministic_sin(pi), 0.0F);
    check_near("cos(pi)", deterministic_cos(pi), -1.0F);

    check_near("sin(-pi)", deterministic_sin(-pi), 0.0F);
    check_near("cos(-pi)", deterministic_cos(-pi), -1.0F);

    // Angles beyond one full rotation
    check_near("sin(2pi)", deterministic_sin(2.0F * pi), 0.0F,
        0.0001F);

    check_near("cos(2pi)", deterministic_cos(2.0F * pi), 1.0F,
        0.0001F);

    check_near("sin(3pi/2)",
        deterministic_sin(3.0F * pi / 2.0F), -1.0F,
        0.0001F);

    check_near("cos(3pi/2)",
        deterministic_cos(3.0F * pi / 2.0F), 0.0F,
        0.0001F);

    check_near("sin(10pi)", deterministic_sin(10.0F * pi), 0.0F,
        0.0001F);

    check_near("cos(10pi)", deterministic_cos(10.0F * pi), 1.0F,
        0.0001F);

    // Invalid inputs
    const float infinity = std::numeric_limits<float>::infinity();
    const float nan = std::numeric_limits<float>::quiet_NaN();

    check_true("sin(infinity)", std::isnan(deterministic_sin(infinity)));
    check_true("cos(infinity)", std::isnan(deterministic_cos(infinity)));

    check_true("sin(NaN)", std::isnan(deterministic_sin(nan)));
    check_true("cos(NaN)", std::isnan(deterministic_cos(nan)));

    check_true("sin(out of range)",
        std::isnan(deterministic_sin(1000001.0F)));

    check_true("cos(out of range)",
        std::isnan(deterministic_cos(-1000001.0F)));

    std::cout << "\n" << (total - failed) << "/" << total
        << " tests passed\n";

    return failed == 0 ? 0 : 1;
}