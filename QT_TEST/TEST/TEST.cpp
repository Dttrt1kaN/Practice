#include "CLass.h"
#include <cstdlib>
#include <cmath>

Integer::Integer() : valueA(0), valueB(0) {}

Integer::Integer(int val) : valueA(val), valueB(val) {}

Integer::Integer(int a, int b) : valueA(a), valueB(b) {}

Integer::Integer(const Integer& other) : valueA(other.valueA), valueB(other.valueB) {}

int Integer::getValueA() const { return valueA; }
int Integer::getValueB() const { return valueB; }

void Integer::setValueA(int a) { valueA = a; }
void Integer::setValueB(int b) { valueB = b; }

int Integer::nod(int a, int b)
{
    a = std::abs(a);
    b = std::abs(b);
    while (a != 0 && b != 0)
    {
        if (a > b)
            a = a % b;
        else
            b = b % a;
    }
    return a + b;
}

long long Integer::nok(int a, int b)
{
    if (a == 0 || b == 0) return 0;
    int gcd = nod(a, b);
    return (static_cast<long long>(std::abs(a)) / gcd) * std::abs(b);
}

bool Integer::isPrime(int n)
{
    if (n <= 1) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;
    for (int i = 3; i * i <= n; i += 2)
    {
        if (n % i == 0) return false;
    }
    return true;
}

std::vector<int> Integer::getPrimeFactors(int n)
{
    std::vector<int> factors;
    n = std::abs(n);
    if (n <= 1) return factors;

    while (n % 2 == 0)
    {
        factors.push_back(2);
        n = n / 2;
    }
    for (int i = 3; i * i <= n; i += 2)
    {
        while (n % i == 0) {
            factors.push_back(i);
            n = n / i;
        }
    }
    if (n > 1) factors.push_back(n);
    return factors;
}

int Integer::nod() const { return nod(valueA, valueB); }
long long Integer::nok() const { return nok(valueA, valueB); }
bool Integer::isPrime() const { return isPrime(valueA); }
std::vector<int> Integer::getPrimeFactors() const { return getPrimeFactors(valueA); }

std::ostream& operator<<(std::ostream& os, const Integer& obj)
{
    os << "Integer{A=" << obj.valueA << ", B=" << obj.valueB << "}";
    return os;
}
