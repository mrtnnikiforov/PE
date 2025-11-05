#include <iostream>
using namespace std;

class rectangle {
private:
    double length, width;

public:
    rectangle();
    double face();
    double face(double *);
    void display(char *);
};

rectangle::rectangle()
{
    do {
        cout << "Length: ";
        cin >> length;
        cout << "Width: ";
        cin >> width;
    }
    while (!((length > 0) && (width > 0)));
}

double rectangle::face()
{
    double area = length * width;
    return area;
}

double rectangle::face(double *p)
{
    double perimeter = 2 * (length + width);
    *p = perimeter;
    double area = length * width;
    return area;
}

void rectangle::display(char *name) {
    cout << "Sides of the rectangle" << name << ":\n";
    cout << "length=" << length << ", width=" << width;
}

int main()
{
    rectangle rect1;
    double p, s;

    rect1.display("rect1");
    cout << "\nThe area of rectangle1 is s=" << rect1.face() << "\n";

    rectangle rect2;
    rect2.display("rect2");
    s = rect2.face(&p);
    cout << "\nThe area of rectangle2 is s = " << s << ", and the perimeter is p = " << p;

    return 0;
}
