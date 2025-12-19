#include <iostream>
using namespace std;

class Queue {
private:
    int* data;
    int frontIndex;
    int rearIndex;
    int maxSize;
    int currentSize;

public:
    Queue(int size) {
        maxSize = size;
        data = new int[maxSize];
        frontIndex = 0;
        rearIndex = -1;
        currentSize = 0;
    }

    ~Queue() {
        delete[] data;
    }

    int& enqueue(int value) {
        if (isFull()) {
            cout << "Queue is full!" << endl;
            return data[rearIndex];
        }
        rearIndex = (rearIndex + 1) % maxSize;
        data[rearIndex] = value;
        currentSize++;
        return data[rearIndex];
    }

    int dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return -1;
        }
        int value = data[frontIndex];
        frontIndex = (frontIndex + 1) % maxSize;
        currentSize--;
        return value;
    }

    const int& front() const {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return data[0];
        }
        return data[frontIndex];
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    bool isFull() const {
        return currentSize == maxSize;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty" << endl;
            return;
        }
        cout << "Queue: ";
        for (int i = 0; i < currentSize; i++) {
            int index = (frontIndex + i) % maxSize;
            cout << data[index] << " ";
        }
        cout << endl;
    }
};

void mergeQueues(Queue &q1, Queue &q2, Queue &result) {
    while (!q1.isEmpty() || !q2.isEmpty()) {
        if (!q1.isEmpty()) {
            result.enqueue(q1.dequeue());
        }
        if (!q2.isEmpty()) {
            result.enqueue(q2.dequeue());
        }
    }
}

int main() {
    Queue q1(5);
    Queue q2(5);

    cout << "Filling queue 1:" << endl;
    for (int i = 1; i <= 5; i++) {
        q1.enqueue(i * 10);
    }
    q1.display();

    cout << "\nFilling queue 2:" << endl;
    for (int i = 1; i <= 5; i++) {
        q2.enqueue(i * 100);
    }
    q2.display();

    Queue result(10);
    cout << "\nMerging queues:" << endl;
    mergeQueues(q1, q2, result);
    result.display();

    cout << "\nTesting enqueue reference:" << endl;
    Queue q3(3);
    int& ref = q3.enqueue(42);
    cout << "Added value: " << ref << endl;
    ref = 100;
    cout << "Queue after modifying reference: ";
    q3.display();

    cout << "\nTesting front() const reference:" << endl;
    const int& frontRef = q3.front();
    cout << "Front element: " << frontRef << endl;

    cout << "\nTesting dequeue:" << endl;
    cout << "Dequeued: " << q3.dequeue() << endl;
    q3.display();

    cout << "\nTesting isEmpty and isFull:" << endl;
    Queue q4(2);
    cout << "Is empty? " << (q4.isEmpty() ? "Yes" : "No") << endl;
    q4.enqueue(1);
    q4.enqueue(2);
    cout << "Is full? " << (q4.isFull() ? "Yes" : "No") << endl;

    return 0;
}

