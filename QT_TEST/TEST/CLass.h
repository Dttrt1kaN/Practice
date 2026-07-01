#ifndef INTEGER_H
#define INTEGER_H

#include <vector>
#include <ostream>

class Integer
{
private:
    int valueA;
    int valueB;

public:
    Integer();
    Integer(int val);
    Integer(int a, int b);
    Integer(const Integer& other);

    int getValueA() const;
    int getValueB() const;

    void setValueA(int a);
    void setValueB(int b);

    static int nod(int a, int b);
    static long long nok(int a, int b);
    static bool isPrime(int n);
    static std::vector<int> getPrimeFactors(int n);

    int nod() const;
    long long nok() const;
    bool isPrime() const;
    std::vector<int> getPrimeFactors() const;

    friend std::ostream& operator<<(std::ostream& os, const Integer& obj);
};

#endif // INTEGER_H
