#include <cmath>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <string>

const double a = -0.9;
const double b = 0.9;

/**
 * Calculates the sum of the series for variant 175
 * S(x) = sum of (-1)^n x^(2n+5) / ((2n+1)(2n+3)(2n+5)), n = 0, 1, ...
 * using the recurrence for terms:
 * t(0) = x^5 / 15, t(n+1) = t(n) * (-x^2) * (2n+1) / (2n+7).
 * The result is the first partial sum whose last term is less than eps
 * in absolute value.
 * @param x point of calculation
 * @param eps precision of calculation
 * @return approximate value of S(x)
 */
double s(double x, double eps)
{
    const double negXSquared = -x * x;
    double term = x * x * x * x * x / 15;
    double sum = term;
    int n = 0;
    while (std::fabs(term) >= eps)
    {
        term *= negXSquared * (2 * n + 1) / (2 * n + 7);
        sum += term;
        ++n;
    }
    return sum;
}

/**
 * Prints the information about the author and the task.
 */
void printIntro()
{
    std::cout << "The author of this program is Ruslan Pavlenko.\n"
              << "Variant 175.\n"
              << "The program calculates the sum of a power series\n"
              << "at the given point with the given precision.\n";
}

/**
 * Reads a real value from the standard input.
 * @param prompt text of the prompt
 * @param what name of the value used in diagnostics
 * @return the value read
 * @throws std::runtime_error if the input is not a real number
 */
double readReal(const char* prompt, const char* what)
{
    double value;
    std::cout << prompt;
    std::cin >> value;
    if (std::cin.fail())
    {
        throw std::runtime_error(
            std::string("Input error while reading ") + what
            + ": a real number is expected.");
    }
    return value;
}

/**
 * Reads the point of calculation and checks that it belongs to [a; b].
 * @return the point of calculation
 * @throws std::runtime_error if reading failed or x is out of [a; b]
 */
double readX()
{
    const double x = readReal("Enter x from [-0.9; 0.9]: ", "x");
    if (!(a <= x && x <= b))
    {
        throw std::runtime_error(
            "Incorrect value of x: it must belong to [-0.9; 0.9].");
    }
    return x;
}

/**
 * Reads the precision of calculation and checks that it is positive.
 * @return the precision of calculation
 * @throws std::runtime_error if reading failed or eps is not positive
 */
double readEps()
{
    const double eps = readReal("Enter positive eps: ", "eps");
    if (!(eps > 0))
    {
        throw std::runtime_error(
            "Incorrect value of eps: it must be positive.");
    }
    return eps;
}

/**
 * Calculates the function and prints the input data and the result.
 * @param x point of calculation
 * @param eps precision of calculation
 */
void calculateAndPrint(double x, double eps)
{
    std::cout << "\n***** do calculations ";
    const double result = s(x, eps);
    std::cout << "done\n";
    std::cout << std::uppercase << std::scientific
              << "for x = " << std::setprecision(7) << x << '\n'
              << "for eps = " << std::setprecision(9) << eps << '\n'
              << std::fixed << std::setprecision(8)
              << "result = " << result << '\n';
}

int main()
{
    printIntro();
    try
    {
        const double x = readX();
        const double eps = readEps();
        calculateAndPrint(x, eps);
    }
    catch (const std::exception& error)
    {
        std::cout << "\n***** error\n" << error.what() << '\n';
    }
    return 0;
}
