#include <cmath>
#include <iomanip>
#include <iostream>
#include <numbers>
#include <optional>

/// Thrown when the argument cannot be used to evaluate the expression.
struct OutOfDomain {};

/**
 * Evaluates the expression of variant 175 at the given point.
 * Performs no checks: the caller guarantees that x is acceptable.
 * @param x argument of the expression
 * @return value of the expression
 */
double f(double x) {
    const double phase = 24.0 / 57.0
        + 9.0 * std::numbers::e / (55.0 * std::numbers::pi);
    return std::cos(phase) * 12.0 / ((x - 14.0) * (x - 3.0))
        + 15.0 * std::sin(x + 10.0) - std::sqrt(x - 15.0);
}

/**
 * Checks that x is acceptable and evaluates the expression.
 * @param x argument of the expression
 * @return value of the expression
 * @throws OutOfDomain if the expression cannot be evaluated at x
 */
double calculate(double x) {
    if (x < 15.0) {
        throw OutOfDomain{};
    }
    return f(x);
}

/**
 * Evaluates the expression, turning a domain error into an empty result.
 * @param x argument of the expression
 * @return the value, or an empty optional if it cannot be evaluated
 */
std::optional<double> tryCalculate(double x) {
    try {
        return calculate(x);
    } catch (const OutOfDomain&) {
        return std::nullopt;
    }
}

/**
 * Prints the input value and the outcome of the calculation.
 * @param x the value entered by the user
 * @param result the computed value, or empty if it is undefined
 */
void printOutcome(double x, const std::optional<double>& result) {
    std::cout << std::fixed;
    std::cout << "for x = " << std::setprecision(5) << x << '\n';
    std::cout << "result = ";
    if (result.has_value()) {
        std::cout << std::setprecision(9) << *result;
    } else {
        std::cout << "undefined";
    }
    std::cout << '\n';
}

int main() {
    std::cout << "The author of this program is Firstname Lastname.\n";
    std::cout << "This program calculates the value of a trigonometric "
                 "expression with a rational part and a square root "
                 "by given x. Variant 175.\n";
    std::cout << "Enter x (x >= 15): ";

    double x{};
    std::cin >> x;

    if (std::cin.fail()) {
        std::cout << "\nwrong input\n";
    } else {
        std::cout << "\n***** do calculations";
        const std::optional<double> result = tryCalculate(x);
        std::cout << " done\n";
        printOutcome(x, result);
    }
}
