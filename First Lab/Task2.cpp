#include <iostream>
#include <iomanip>
#include <string>
#include <limits>

class Worker {
    int socialNumber;
    std::string name;
    int yearsOfExperience;
    std::string currentPosition;
    static const int MAX_SALARIES = 12;
    double salaries[MAX_SALARIES];
    int salaryCount;

    bool isSocialNumberValid(int socialNum) const {
        return socialNum > 0;
    }

    bool isExperienceValid(int experience) const {
        return experience >= 0 && experience <= 50;
    }

    bool isSalaryValid(double salary) const {
        return salary > 0 && salary <= 100000;
    }

public:
    static bool isSocialNumberValidStatic(int socialNum) {
        return socialNum > 0;
    }

    static bool isExperienceValidStatic(int experience) {
        return experience >= 0 && experience <= 50;
    }

    static bool isSalaryValidStatic(double salary) {
        return salary > 0 && salary <= 100000;
    }

    Worker() {
        socialNumber = 0;
        yearsOfExperience = 0;
        salaryCount = 0;

        std::cout << "Enter current position: ";
        std::cin.ignore();
        std::getline(std::cin, currentPosition);

        std::cout << "Enter worker's name: ";
        std::getline(std::cin, name);
    }

    Worker(int socialNum, const std::string& workerName, int experience, const std::string& position) {
        setSocialNumber(socialNum);
        setName(workerName);
        setYearsOfExperience(experience);
        setCurrentPosition(position);
        salaryCount = 0;
    }

    void setSocialNumber(int socialNum) {
        if (isSocialNumberValid(socialNum)) {
            socialNumber = socialNum;
        } else {
            socialNumber = 0;
        }
    }

    void setName(const std::string& workerName) {
        name = workerName;
    }

    void setYearsOfExperience(int experience) {
        if (isExperienceValid(experience)) {
            yearsOfExperience = experience;
        } else {
            yearsOfExperience = 0;
        }
    }

    void setCurrentPosition(const std::string& position) {
        currentPosition = position;
    }

    void addSalary(double salary) {
        if (salaryCount < MAX_SALARIES && isSalaryValid(salary)) {
            salaries[salaryCount] = salary;
            salaryCount++;
        }
    }

    double calculateAverageSalary() const {
        if (salaryCount == 0) return 0.0;

        double sum = 0.0;
        for (int i = 0; i < salaryCount; i++) {
            sum += salaries[i];
        }
        return sum / salaryCount;
    }

    double findMinimumSalary() const {
        if (salaryCount == 0) return 0.0;

        double minSalary = salaries[0];
        for (int i = 1; i < salaryCount; i++) {
            if (salaries[i] < minSalary) {
                minSalary = salaries[i];
            }
        }
        return minSalary;
    }

    void displayWorkerInfo() const {
        std::cout << "\nWorker Information:" << std::endl;
        std::cout << "Social Number: " << socialNumber << std::endl;
        std::cout << "Name: " << name << std::endl;
        std::cout << "Years of Experience: " << yearsOfExperience << std::endl;
        std::cout << "Current Position: " << currentPosition << std::endl;

        if (salaryCount > 0) {
            std::cout << "Salaries: ";
            for (int i = 0; i < salaryCount; i++) {
                std::cout << std::fixed << std::setprecision(2) << salaries[i];
                if (i < salaryCount - 1) std::cout << ", ";
            }
            std::cout << std::endl;
            std::cout << "Average Salary: " << std::fixed << std::setprecision(2)
                      << calculateAverageSalary() << std::endl;
            std::cout << "Minimum Salary: " << std::fixed << std::setprecision(2)
                      << findMinimumSalary() << std::endl;
        } else {
            std::cout << "No salaries recorded." << std::endl;
        }
    }

    int getSocialNumber() const { return socialNumber; }
    std::string getName() const { return name; }
    int getYearsOfExperience() const { return yearsOfExperience; }
    std::string getCurrentPosition() const { return currentPosition; }
    int getSalaryCount() const { return salaryCount; }
};

int main() {
    int socialNum, experience;
    std::string name, position;
    char choice;

    do {
        std::cout << "Choose constructor type:" << std::endl;
        std::cout << "1. Default constructor (keyboard input for position)" << std::endl;
        std::cout << "2. Parameterized constructor" << std::endl;
        std::cout << "Enter choice (1 or 2): ";

        int constructorChoice;
        while (true) {
            if (!(std::cin >> constructorChoice) || (constructorChoice != 1 && constructorChoice != 2)) {
                std::cout << "Invalid choice. Please enter 1 or 2: ";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            break;
        }

        Worker worker;

        if (constructorChoice == 2) {
            while (true) {
                std::cout << "Enter social number (positive integer): ";
                if (!(std::cin >> socialNum)) {
                    std::cout << "Invalid input. Please enter a positive integer." << std::endl;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    continue;
                }
                if (Worker::isSocialNumberValidStatic(socialNum)) break;
                std::cout << "Social number must be positive." << std::endl;
            }

            std::cout << "Enter worker's name: ";
            std::cin.ignore();
            std::getline(std::cin, name);

            while (true) {
                std::cout << "Enter years of experience (0-50): ";
                if (!(std::cin >> experience)) {
                    std::cout << "Invalid input. Please enter an integer." << std::endl;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    continue;
                }
                if (Worker::isExperienceValidStatic(experience)) break;
                std::cout << "Experience must be between 0 and 50 years." << std::endl;
            }

            std::cout << "Enter current position: ";
            std::cin.ignore();
            std::getline(std::cin, position);

            worker = Worker(socialNum, name, experience, position);
        }

        std::cout << "\nHow many salaries would you like to add? (max 12): ";
        int numSalaries;
        while (true) {
            if (!(std::cin >> numSalaries) || numSalaries < 0 || numSalaries > 12) {
                std::cout << "Please enter a number between 0 and 12: ";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            break;
        }

        for (int i = 0; i < numSalaries; i++) {
            double salary;
            while (true) {
                std::cout << "Enter salary " << (i + 1) << " (positive amount up to 100000): ";
                if (!(std::cin >> salary)) {
                    std::cout << "Invalid input. Please enter a positive number." << std::endl;
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    continue;
                }
                if (Worker::isSalaryValidStatic(salary)) break;
                std::cout << "Salary must be positive and not exceed 100000." << std::endl;
            }
            worker.addSalary(salary);
        }

        worker.displayWorkerInfo();

        std::cout << "\nDo you want to create another worker? (y/n): ";
        std::cin >> choice;

        std::cin.clear();
        std::cin.ignore(10000, '\n');

    } while (choice == 'y' || choice == 'Y');

    return 0;
}
