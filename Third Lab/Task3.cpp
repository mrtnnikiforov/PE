#include <iostream>
#include <cstring>
using namespace std;

class Student {
private:
    char* name;
    int facultyNumber;
    double grade;

public:
    Student() {
        name = nullptr;
        facultyNumber = 0;
        grade = 0.0;
    }

    Student(const char* studentName, int facNum, double studentGrade) {
        name = new char[strlen(studentName) + 1];
        strcpy(name, studentName);
        facultyNumber = facNum;
        grade = studentGrade;
    }

    Student(const Student& other) {
        if (other.name != nullptr) {
            name = new char[strlen(other.name) + 1];
            strcpy(name, other.name);
        } else {
            name = nullptr;
        }
        facultyNumber = other.facultyNumber;
        grade = other.grade;
    }

    Student& operator=(const Student& other) {
        if (this != &other) {
            delete[] name;
            if (other.name != nullptr) {
                name = new char[strlen(other.name) + 1];
                strcpy(name, other.name);
            } else {
                name = nullptr;
            }
            facultyNumber = other.facultyNumber;
            grade = other.grade;
        }
        return *this;
    }

    ~Student() {
        delete[] name;
    }

    const char* getName() const { return name; }
    int getFacultyNumber() const { return facultyNumber; }
    double getGrade() const { return grade; }
    void setGrade(double newGrade) { grade = newGrade; }

    void display() const {
        if (name != nullptr) {
            cout << "Name: " << name << ", Faculty Number: " << facultyNumber
                 << ", Grade: " << grade << endl;
        }
    }
};

class StudentList {
private:
    Student* students;
    int capacity;
    int count;

public:
    StudentList(int initialCapacity) {
        capacity = initialCapacity;
        students = new Student[capacity];
        count = 0;
    }

    ~StudentList() {
        delete[] students;
    }

    void add(const Student& s) {
        if (count < capacity) {
            students[count] = s;
            count++;
        } else {
            cout << "List is full!" << endl;
        }
    }

    Student& getBest() {
        if (count == 0) {
            cout << "List is empty!" << endl;
            return students[0];
        }
        int bestIndex = 0;
        for (int i = 1; i < count; i++) {
            if (students[i].getGrade() > students[bestIndex].getGrade()) {
                bestIndex = i;
            }
        }
        return students[bestIndex];
    }

    const Student& getByIndex(int i) const {
        if (i >= 0 && i < count) {
            return students[i];
        }
        cout << "Index out of range!" << endl;
        return students[0];
    }

    void swapStudents(int i, int j) {
        if (i >= 0 && i < count && j >= 0 && j < count) {
            Student& s1 = students[i];
            Student& s2 = students[j];
            Student temp = s1;
            s1 = s2;
            s2 = temp;
        } else {
            cout << "Invalid indices!" << endl;
        }
    }

    void displayAll() const {
        cout << "\nStudent List:" << endl;
        for (int i = 0; i < count; i++) {
            cout << i + 1 << ". ";
            students[i].display();
        }
    }

    int getCount() const { return count; }
};

int main() {
    StudentList list(10);

    cout << "Adding 5 students to the list:" << endl;
    list.add(Student("Ivan Petrov", 12345, 5.5));
    list.add(Student("Maria Georgieva", 12346, 5.8));
    list.add(Student("Georgi Ivanov", 12347, 4.9));
    list.add(Student("Elena Dimitrova", 12348, 5.2));
    list.add(Student("Petar Nikolov", 12349, 5.7));

    list.displayAll();

    cout << "\nFinding the best student:" << endl;
    Student& bestStudent = list.getBest();
    bestStudent.display();

    cout << "\nIncreasing best student's grade by 0.5 (if not already 6.0):" << endl;
    double currentGrade = bestStudent.getGrade();
    if (currentGrade < 6.0) {
        double newGrade = currentGrade + 0.5;
        if (newGrade > 6.0) {
            newGrade = 6.0;
        }
        bestStudent.setGrade(newGrade);
        cout << "New grade: " << newGrade << endl;
    } else {
        cout << "Grade is already maximum (6.0)" << endl;
    }

    list.displayAll();

    cout << "\nTesting getByIndex (getting student at index 2):" << endl;
    const Student& student = list.getByIndex(2);
    student.display();

    cout << "\nTesting swapStudents (swapping students at indices 0 and 4):" << endl;
    cout << "Before swap:" << endl;
    list.getByIndex(0).display();
    list.getByIndex(4).display();

    list.swapStudents(0, 4);

    cout << "After swap:" << endl;
    list.getByIndex(0).display();
    list.getByIndex(4).display();

    list.displayAll();

    return 0;
}

