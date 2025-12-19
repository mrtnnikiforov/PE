#include <iostream>
#include <limits>

class Line {
    int length;

    bool isLengthValid(int length) const {
        return length > 0 && length <= 100;
    }

public:
    static bool isLengthValidStatic(int length) {
        return length > 0 && length <= 100;
    }

    Line(int length = 1) {
        setLength(length);
        drawLine();
    }

    ~Line() {
        eraseLine();
    }

    void setLength(int len) {
        if (isLengthValid(length)) {
            length = len;
        } else {
            length = 1;
        }
    }

    void drawLine() const {
        std::cout << "Drawing line with length " << length << ": ";
        for (int i = 0; i < length; i++) {
            std::cout << "*";
        }
        std::cout << std::endl;
    }

    void eraseLine() const {
        std::cout << "Erasing line with length " << length << ": ";
        for (int i = 0; i < length; i++) {
            std::cout << " ";
        }
        std::cout << " (line erased)" << std::endl;
    }

    void redrawLine() const {
        drawLine();
    }

    int getLength() const { return length; }
};

int main() {
    int length;
    char choice;

    do {
        std::cout << "\n=== Line Drawing System ===" << std::endl;

        while (true) {
            std::cout << "Enter line length (1-100): ";
            if (!(std::cin >> length)) {
                std::cout << "Invalid input. Please enter an integer for length." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (Line::isLengthValidStatic(length)) break;
            std::cout << "Length out of range. Please enter a value between 1 and 100." << std::endl;
        }

        {
            Line userLine(length);

            std::cout << "\nLine operations:" << std::endl;
            std::cout << "Current length: " << userLine.getLength() << std::endl;

            char operationChoice;
            do {
                std::cout << "\nChoose operation:" << std::endl;
                std::cout << "r - Redraw line" << std::endl;
                std::cout << "l - Change length" << std::endl;
                std::cout << "e - Exit (destructor will erase line)" << std::endl;
                std::cout << "Enter choice: ";
                std::cin >> operationChoice;

                switch (operationChoice) {
                    case 'r':
                    case 'R':
                        userLine.redrawLine();
                        break;
                    case 'l':
                    case 'L': {
                        int newLength;
                        while (true) {
                            std::cout << "Enter new length (1-100): ";
                            if (!(std::cin >> newLength)) {
                                std::cout << "Invalid input. Please enter an integer." << std::endl;
                                std::cin.clear();
                                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                                continue;
                            }
                            if (Line::isLengthValidStatic(newLength)) break;
                            std::cout << "Length out of range. Please enter a value between 1 and 100." << std::endl;
                        }
                        userLine.setLength(newLength);
                        userLine.redrawLine();
                        std::cout << "New length set to: " << userLine.getLength() << std::endl;
                        break;
                    }
                    case 'e':
                    case 'E':
                        std::cout << "Exiting line operations..." << std::endl;
                        break;
                    default:
                        std::cout << "Invalid choice. Please enter 'r', 'l', or 'e'." << std::endl;
                        break;
                }
            } while (operationChoice != 'e' && operationChoice != 'E');

            std::cout << "\nDestructor will be called when line object goes out of scope:" << std::endl;
        }

        std::cout << "\nDo you want to create another line? (y/n): ";
        std::cin >> choice;

        std::cin.clear();
        std::cin.ignore(10000, '\n');

    } while (choice == 'y' || choice == 'Y');

    return 0;
}
