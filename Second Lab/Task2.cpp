#include <iostream>
using namespace std;

class truck;

class car {
    int passengers;
    int speed;
public:
    car(int p, int s) { passengers = p; speed = s; }
    friend int sp_greater(car c, truck t);
    friend double travel_time(car c, double distance);
    friend double travel_time(truck t, double distance);
};

class truck {
    int speed;
public:
    truck(int s) { speed = s; }
    friend int sp_greater(car c, truck t);
    friend double travel_time(car c, double distance);
    friend double travel_time(truck t, double distance);
};

int sp_greater(car c, truck t)
{
    return c.speed - t.speed;
}


double travel_time(car c, double distance)
{
    if (c.speed == 0) {
        cout << "Error - > Car speed is zero\n";
        return -1;
    }
    return distance / c.speed;
}


double travel_time(truck t, double distance)
{
    if (t.speed == 0) {
        cout << "Error - > Truck speed is zero, cannot calculate time!\n";
        return -1;
    }
    return distance / t.speed;
}

int main()
{
    int result;
    double time_result;
    double distance = 240;

    car c1(6, 55), c2(2, 120);
    truck t1(55), t2(72);

    cout << "Comparing c1 (speed: 55) and t1 (speed: 55):\n";
    result = sp_greater(c1, t1);
    if(result < 0) cout << "Truck is faster.\n";
    else if(result == 0) cout << "Car and truck speed is the same.\n";
    else cout << "Car is faster.\n";

    cout << "\nComparing c2 (speed: 120) and t2 (speed: 72):\n";
    result = sp_greater(c2, t2);
    if(result < 0) cout << "Truck is faster.\n";
    else if(result == 0) cout << "Car and truck speed is the same.\n";
    else cout << "Car is faster.\n";

    cout << "Distance to travel: " << distance << " km\n\n";

    cout << "Car c1 (6 passengers, speed: 55 km/h):\n";
    time_result = travel_time(c1, distance);
    if (time_result >= 0) {
        cout << "Time needed: " << time_result << " hours\n";
    }

    cout << "\nCar c2 (2 passengers, speed: 120 km/h):\n";
    time_result = travel_time(c2, distance);
    if (time_result >= 0) {
        cout << "Time needed: " << time_result << " hours\n";
    }

    cout << "\nTruck t1 (speed: 55 km/h):\n";
    time_result = travel_time(t1, distance);
    if (time_result >= 0) {
        cout << "Time needed: " << time_result << " hours\n";
    }

    cout << "\nTruck t2 (speed: 72 km/h):\n";
    time_result = travel_time(t2, distance);
    if (time_result >= 0) {
        cout << "Time needed: " << time_result << " hours\n";
    }

    cout << "\n=== Time Comparison ===\n";
    double car_time = travel_time(c2, distance);
    double truck_time = travel_time(t2, distance);

    cout << "For " << distance << " km:\n";
    cout << "Fastest car (c2) needs: " << car_time << " hours\n";
    cout << "Fastest truck (t2) needs: " << truck_time << " hours\n";

    if (car_time < truck_time) {
        cout << "The car is faster for this distance.\n";
    } else if (car_time > truck_time) {
        cout << "The truck is faster for this distance.\n";
    } else {
        cout << "Both vehicles need the same time.\n";
    }

    return 0;
}
