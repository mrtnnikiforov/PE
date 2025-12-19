#include <iostream>
using namespace std;

class Stack {
private:
    static const int MAX_SIZE = 26;
    char data[MAX_SIZE];
    int top;

public:
    Stack() {
        top = -1;
    }

    void push(char c) {
        if (top < MAX_SIZE - 1) {
            data[++top] = c;
        } else {
            cout << "Stack overflow!" << endl;
        }
    }

    char pop() {
        if (top >= 0) {
            return data[top--];
        } else {
            cout << "Stack underflow!" << endl;
            return '\0';
        }
    }

    void display() {
        for (int i = top; i >= 0; i--) {
            cout << data[i] << " ";
        }
        cout << endl;
    }
};

Stack loadstack() {
    Stack s;
    for (char c = 'a'; c <= 'z'; c++) {
        s.push(c);
    }
    return s;
}


Stack loadstack(int upper) {
    Stack s;
    if (upper == 1) {
        for (char c = 'A'; c <= 'Z'; c++) {
            s.push(c);
        }
    } else {
        for (char c = 'a'; c <= 'z'; c++) {
            s.push(c);
        }
    }
    return s;
}

int main() {
    cout << "\nloadstack()" << endl;
    Stack stack1 = loadstack();
    stack1.display();

    cout << "\nloadstack(1)" << endl;
    Stack stack2 = loadstack(1);
    stack2.display();

    cout << "\nloadstack(0)" << endl;
    Stack stack3 = loadstack(0);
    stack3.display();


    cout << "\n4. Popping elements from UPPERCASE stack:" << endl;
    cout << "Popped: " << stack2.pop() << endl;
    stack2.display();

    return 0;
}
