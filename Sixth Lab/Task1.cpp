#include <iostream>
using namespace std;

class RINT {
private:
    int value;

public:
    RINT() : value(0) {}

    RINT(int v) : value(v) {}

    RINT operator+() const {
        return RINT(+value);
    }

    RINT operator-() const {
        return RINT(-value);
    }

    RINT operator+(const RINT& other) const {
        return RINT(value + other.value);
    }

    RINT operator-(const RINT& other) const {
        return RINT(value - other.value);
    }

    RINT operator*(const RINT& other) const {
        return RINT(value * other.value);
    }

    RINT operator/(const RINT& other) const {
        if (other.value == 0) {
            cout << "Error: Division by zero!" << endl;
            return RINT(0);
        }
        return RINT(value / other.value);
    }

    int getValue() const {
        return value;
    }

    void display() const {
        cout << value;
    }

    friend ostream& operator<<(ostream& os, const RINT& r) {
        os << r.value;
        return os;
    }
};

int main() {
    cout << "=== RINT Class Demonstration ===" << endl << endl;

    RINT a(10);
    RINT b(5);
    RINT c(3);

    cout << "Initial values:" << endl;
    cout << "a = " << a << endl;
    cout << "b = " << b << endl;
    cout << "c = " << c << endl << endl;

    cout << "--- Unary Operators ---" << endl;
    RINT positive = +a;
    RINT negative = -a;
    cout << "+a = " << positive << endl;
    cout << "-a = " << negative << endl << endl;

    cout << "--- Binary Addition ---" << endl;
    RINT sum1 = a + b;
    cout << "a + b = " << sum1 << endl;

    RINT sum2 = a + c;
    cout << "a + c = " << sum2 << endl << endl;

    cout << "--- Binary Subtraction ---" << endl;
    RINT diff1 = a - b;
    cout << "a - b = " << diff1 << endl;

    RINT diff2 = b - a;
    cout << "b - a = " << diff2 << endl << endl;

    cout << "--- Multiplication ---" << endl;
    RINT product1 = a * b;
    cout << "a * b = " << product1 << endl;

    RINT product2 = b * c;
    cout << "b * c = " << product2 << endl << endl;

    cout << "--- Division ---" << endl;
    RINT quotient1 = a / b;
    cout << "a / b = " << quotient1 << endl;

    RINT quotient2 = a / c;
    cout << "a / c = " << quotient2 << endl << endl;

    cout << "--- Complex Expressions ---" << endl;
    RINT result1 = a + b * c;
    cout << "a + b * c = " << result1 << endl;

    RINT result2 = (a + b) * c;
    cout << "(a + b) * c = " << result2 << endl;

    RINT result3 = a - b + c;
    cout << "a - b + c = " << result3 << endl;

    RINT result4 = a * b / c;
    cout << "a * b / c = " << result4 << endl << endl;

    cout << "--- Chained Operations ---" << endl;
    RINT x(20);
    RINT y(4);
    RINT z(2);

    cout << "x = " << x << ", y = " << y << ", z = " << z << endl;
    RINT result5 = x / y / z;
    cout << "x / y / z = " << result5 << endl;

    RINT result6 = x - y - z;
    cout << "x - y - z = " << result6 << endl << endl;

    cout << "--- Division by Zero Test ---" << endl;
    RINT zero(0);
    RINT divByZero = a / zero;
    cout << "a / 0 = " << divByZero << endl << endl;

    cout << "--- Negative Number Operations ---" << endl;
    RINT neg1(-15);
    RINT neg2(-3);

    cout << "neg1 = " << neg1 << ", neg2 = " << neg2 << endl;
    cout << "neg1 + neg2 = " << (neg1 + neg2) << endl;
    cout << "neg1 - neg2 = " << (neg1 - neg2) << endl;
    cout << "neg1 * neg2 = " << (neg1 * neg2) << endl;
    cout << "neg1 / neg2 = " << (neg1 / neg2) << endl;
    cout << "-neg1 = " << (-neg1) << endl;

    return 0;
}

