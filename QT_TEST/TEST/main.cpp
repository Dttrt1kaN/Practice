#include <iostream>
using namespace std;

class Class
{
private:
    int value;

public:
    Class(int val = 0) : value(val) {}
    int getValue() const { return value; }
    void setValue(int val) { value = val; }
    static int nod(int a, int b)
    {
        a = abs(a);
        b = abs(b);

        while (a != 0 && b != 0)
        {
            if (a > b)
            {
                a = a % b;
            }
            else
            {
                b = b % a;
            }
        }
        return a + b;
    }

    static long long nok(int a, int b)
    {
        if (a == 0 || b == 0) return 0;

        int gcd = nod(a, b);
        return (static_cast<long long>(a) / gcd) * b;
    }

    int nodWith(int other) const
    {
        return nod(value, other);
    }

    long long nokWith(int other) const
    {
        return nok(value, other);
    }

    friend ostream& operator<<(ostream& os, const Class& obj)
    {
        os << obj.value;
        return os;
    }
};


int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");

    int a, b;
    cout << "Vvedite 2 chisla: ";
    cin >> a >> b;

    cout << "\nStaticheskiy metod" << endl;
    cout << "NOD(" << a << ", " << b << ") = " << Class::nod(a, b) << endl;
    cout << "NOK(" << a << ", " << b << ") = " << Class::nok(a, b) << endl;

    cout << "\nMetod Objecta" << endl;
    Class num1(a);
    cout << "NOD(" << num1 << ", " << b << ") = " << num1.nodWith(b) << endl;
    cout << "NOK(" << num1 << ", " << b << ") = " << num1.nokWith(b) << endl;

    cout << "\nRabota s dvumya objectami" << endl;
    Class x(a), y(b);
    cout << "NOD: " << Class::nod(x.getValue(), y.getValue()) << endl;
    cout << "NOK: " << Class::nok(x.getValue(), y.getValue()) << endl;

    return 0;
}
