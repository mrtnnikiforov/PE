#include <iostream>
using namespace std;

class pr2;

class pr1 {
private:
    int printing;
public:
    pr1() { printing = 0; }
    void set_print(int status) { printing = status; }
    friend bool inuse(pr1 p1, pr2 p2);
    void display_status(const char* name) const {
        cout << name << " printing status: " << (printing ? "PRINTING" : "IDLE") << endl;
    }
};

class pr2 {
private:
    int printing;
public:
    pr2() { printing = 0; }
    void set_print(int status) { printing = status; }
    friend bool inuse(pr1 p1, pr2 p2);
    void display_status(const char* name) const {
        cout << name << " printing status: " << (printing ? "PRINTING" : "IDLE") << endl;
    }
};

bool inuse(pr1 p1, pr2 p2) {
    return (p1.printing != 0) || (p2.printing != 0);
}

int main() {
    pr1 printer1;
    pr2 printer2;

    cout << "both printers idle:\n";
    printer1.display_status("Printer1 (pr1)");
    printer2.display_status("Printer2 (pr2)");
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    cout << "Printer1 starts printing:\n";
    printer1.set_print(1);
    printer1.display_status("Printer1 (pr1)");
    printer2.display_status("Printer2 (pr2)");
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    cout << "Printer2 also starts printing:\n";
    printer2.set_print(1);
    printer1.display_status("Printer1 (pr1)");
    printer2.display_status("Printer2 (pr2)");
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    cout << "Printer1 stops, Printer2 continues:\n";
    printer1.set_print(0);
    printer1.display_status("Printer1 (pr1)");
    printer2.display_status("Printer2 (pr2)");
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    cout << "Both printers stop:\n";
    printer2.set_print(0);
    printer1.display_status("Printer1 (pr1)");
    printer2.display_status("Printer2 (pr2)");
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    cout << "Testing different status values:\n";
    printer1.set_print(5);
    printer2.set_print(0);
    cout << "Printer1 status = 5, Printer2 status = 0\n";
    cout << "Is any printer in use? " << (inuse(printer1, printer2) ? "YES" : "NO") << "\n\n";

    return 0;
}


