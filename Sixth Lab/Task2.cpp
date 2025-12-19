#include <iostream>
using namespace std;

class Vec4 {
private:
    float data[4];

public:
    Vec4() {
        for (int i = 0; i < 4; i++) {
            data[i] = 0.0f;
        }
    }

    Vec4(float x, float y, float z, float w) {
        data[0] = x;
        data[1] = y;
        data[2] = z;
        data[3] = w;
    }

    float& operator[](int index) {
        if (index < 0 || index >= 4) {
            cout << "Index out of bounds!" << endl;
            return data[0];
        }
        return data[index];
    }

    const float& operator[](int index) const {
        if (index < 0 || index >= 4) {
            cout << "Index out of bounds!" << endl;
            return data[0];
        }
        return data[index];
    }

    Vec4 operator+(const Vec4& other) const {
        return Vec4(data[0] + other.data[0],
                    data[1] + other.data[1],
                    data[2] + other.data[2],
                    data[3] + other.data[3]);
    }

    Vec4 operator-(const Vec4& other) const {
        return Vec4(data[0] - other.data[0],
                    data[1] - other.data[1],
                    data[2] - other.data[2],
                    data[3] - other.data[3]);
    }

    Vec4 operator*(const Vec4& other) const {
        return Vec4(data[0] * other.data[0],
                    data[1] * other.data[1],
                    data[2] * other.data[2],
                    data[3] * other.data[3]);
    }

    Vec4 operator/(const Vec4& other) const {
        Vec4 result;
        for (int i = 0; i < 4; i++) {
            if (other.data[i] == 0.0f) {
                cout << "Warning: Division by zero at index " << i << endl;
                result.data[i] = 0.0f;
            } else {
                result.data[i] = data[i] / other.data[i];
            }
        }
        return result;
    }

    Vec4 operator+(float scalar) const {
        return Vec4(data[0] + scalar,
                    data[1] + scalar,
                    data[2] + scalar,
                    data[3] + scalar);
    }

    Vec4 operator-(float scalar) const {
        return Vec4(data[0] - scalar,
                    data[1] - scalar,
                    data[2] - scalar,
                    data[3] - scalar);
    }

    Vec4 operator*(float scalar) const {
        return Vec4(data[0] * scalar,
                    data[1] * scalar,
                    data[2] * scalar,
                    data[3] * scalar);
    }

    Vec4 operator/(float scalar) const {
        if (scalar == 0.0f) {
            cout << "Error: Division by zero!" << endl;
            return Vec4();
        }
        return Vec4(data[0] / scalar,
                    data[1] / scalar,
                    data[2] / scalar,
                    data[3] / scalar);
    }

    friend Vec4 operator+(float scalar, const Vec4& vec) {
        return vec + scalar;
    }

    friend Vec4 operator-(float scalar, const Vec4& vec) {
        return Vec4(scalar - vec.data[0],
                    scalar - vec.data[1],
                    scalar - vec.data[2],
                    scalar - vec.data[3]);
    }

    friend Vec4 operator*(float scalar, const Vec4& vec) {
        return vec * scalar;
    }

    friend Vec4 operator/(float scalar, const Vec4& vec) {
        Vec4 result;
        for (int i = 0; i < 4; i++) {
            if (vec.data[i] == 0.0f) {
                cout << "Warning: Division by zero at index " << i << endl;
                result.data[i] = 0.0f;
            } else {
                result.data[i] = scalar / vec.data[i];
            }
        }
        return result;
    }

    void display() const {
        cout << "[" << data[0] << ", " << data[1] << ", "
             << data[2] << ", " << data[3] << "]";
    }

    friend ostream& operator<<(ostream& os, const Vec4& vec) {
        os << "[" << vec.data[0] << ", " << vec.data[1] << ", "
           << vec.data[2] << ", " << vec.data[3] << "]";
        return os;
    }
};

int main() {
    cout << "=== Vec4 Class Demonstration ===" << endl << endl;

    Vec4 v1(1.0f, 2.0f, 3.0f, 4.0f);
    Vec4 v2(5.0f, 6.0f, 7.0f, 8.0f);
    Vec4 v3(2.0f, 2.0f, 2.0f, 2.0f);

    cout << "Initial vectors:" << endl;
    cout << "v1 = " << v1 << endl;
    cout << "v2 = " << v2 << endl;
    cout << "v3 = " << v3 << endl << endl;

    cout << "--- Indexing Operator [] ---" << endl;
    cout << "v1[0] = " << v1[0] << endl;
    cout << "v1[1] = " << v1[1] << endl;
    cout << "v1[2] = " << v1[2] << endl;
    cout << "v1[3] = " << v1[3] << endl << endl;

    cout << "Modifying v1[0]:" << endl;
    v1[0] = 10.0f;
    cout << "v1 = " << v1 << endl << endl;
    v1[0] = 1.0f;

    cout << "--- Vector + Vector ---" << endl;
    Vec4 sum = v1 + v2;
    cout << "v1 + v2 = " << sum << endl << endl;

    cout << "--- Vector - Vector ---" << endl;
    Vec4 diff = v2 - v1;
    cout << "v2 - v1 = " << diff << endl << endl;

    cout << "--- Vector * Vector (component-wise) ---" << endl;
    Vec4 product = v1 * v3;
    cout << "v1 * v3 = " << product << endl << endl;

    cout << "--- Vector / Vector (component-wise) ---" << endl;
    Vec4 quotient = v2 / v3;
    cout << "v2 / v3 = " << quotient << endl << endl;

    cout << "--- Vector + Scalar ---" << endl;
    Vec4 sumScalar1 = v1 + 5.0f;
    cout << "v1 + 5.0 = " << sumScalar1 << endl;

    Vec4 sumScalar2 = 5.0f + v1;
    cout << "5.0 + v1 = " << sumScalar2 << endl << endl;

    cout << "--- Vector - Scalar ---" << endl;
    Vec4 diffScalar1 = v2 - 3.0f;
    cout << "v2 - 3.0 = " << diffScalar1 << endl;

    Vec4 diffScalar2 = 10.0f - v1;
    cout << "10.0 - v1 = " << diffScalar2 << endl << endl;

    cout << "--- Vector * Scalar ---" << endl;
    Vec4 productScalar1 = v1 * 2.0f;
    cout << "v1 * 2.0 = " << productScalar1 << endl;

    Vec4 productScalar2 = 3.0f * v1;
    cout << "3.0 * v1 = " << productScalar2 << endl << endl;

    cout << "--- Vector / Scalar ---" << endl;
    Vec4 quotientScalar1 = v2 / 2.0f;
    cout << "v2 / 2.0 = " << quotientScalar1 << endl;

    Vec4 quotientScalar2 = 12.0f / v3;
    cout << "12.0 / v3 = " << quotientScalar2 << endl << endl;

    cout << "--- Complex Expressions ---" << endl;
    Vec4 result1 = (v1 + v2) * 2.0f;
    cout << "(v1 + v2) * 2.0 = " << result1 << endl;

    Vec4 result2 = v2 - v1 * 2.0f;
    cout << "v2 - v1 * 2.0 = " << result2 << endl;

    Vec4 result3 = (v2 / v3) + v1;
    cout << "(v2 / v3) + v1 = " << result3 << endl << endl;

    cout << "--- Chained Operations ---" << endl;
    Vec4 v4(10.0f, 20.0f, 30.0f, 40.0f);
    cout << "v4 = " << v4 << endl;

    Vec4 chained = v4 / 2.0f + v1 * 3.0f - v3;
    cout << "v4 / 2.0 + v1 * 3.0 - v3 = " << chained << endl << endl;

    cout << "--- Division by Zero Tests ---" << endl;
    Vec4 zero(0.0f, 0.0f, 0.0f, 0.0f);
    cout << "zero = " << zero << endl;

    Vec4 divByZeroVec = v1 / zero;
    cout << "v1 / zero = " << divByZeroVec << endl;

    Vec4 divByZeroScalar = v1 / 0.0f;
    cout << "v1 / 0.0 = " << divByZeroScalar << endl << endl;

    cout << "--- Index Out of Bounds Test ---" << endl;
    cout << "Accessing v1[5]: " << v1[5] << endl;
    cout << "Accessing v1[-1]: " << v1[-1] << endl << endl;

    cout << "--- Practical Example: 3D Point with Homogeneous Coordinate ---" << endl;
    Vec4 point1(1.0f, 2.0f, 3.0f, 1.0f);
    Vec4 point2(4.0f, 5.0f, 6.0f, 1.0f);

    cout << "Point 1: " << point1 << endl;
    cout << "Point 2: " << point2 << endl;

    Vec4 midpoint = (point1 + point2) / 2.0f;
    cout << "Midpoint: " << midpoint << endl;

    Vec4 direction = point2 - point1;
    cout << "Direction vector: " << direction << endl;

    return 0;
}

