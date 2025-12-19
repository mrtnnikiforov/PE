#include <iostream>
#include <iomanip>

class TimeFormatter {
    int hour;
    int minute;
    int second;

    bool isTimeValid(int hours, int minutes, int seconds) const {
        return (hours >= 0 && hours <= 23)
        && (minutes >= 0 && minutes <= 59)
        && (seconds >= 0 && seconds <= 59);
    }

public:
    static bool areSecondsValid(int seconds) {
        return (seconds >= 0 && seconds <= 59);
    }

    static bool areMinutesValid(int minutes) {
        return (minutes >= 0 && minutes <= 59);
    }

    static bool areHoursValid(int hours) {
        return (hours >= 0 && hours <= 23);
    }

    TimeFormatter(int hours = 0, int minutes = 0, int seconds = 0) {
        setTime(hours, minutes, seconds);
    }

    void setTime(int hours, int minutes, int seconds) {
        if (isTimeValid(hours, minutes, seconds)) {
            hour = hours;
            minute = minutes;
            second = seconds;
        } else {
            hour = 0;
            minute = 0;
            second = 0;
        }
    }


    void printInTwentyFourHourFormat() const {
        std::cout << std::setfill('0') << std::setw(2) << hour << ":"
                  << std::setw(2) << minute << ":"
                  << std::setw(2) << second << std::endl;
    }


    void printInTwelveHourFormat() const {
        int displayHour = hour;
        std::string period = "AM";

        if (hour == 0) {
            displayHour = 12;
        } else if (hour == 12) {
            period = "PM";
        } else if (hour > 12) {
            displayHour = hour - 12;
            period = "PM";
        }

        std::cout << std::setfill('0') << std::setw(2) << displayHour << ":"
                  << std::setw(2) << minute << ":"
                  << std::setw(2) << second << " " << period << std::endl;
    }


    int getHour() const { return hour; }
    int getMinute() const { return minute; }
    int getSecond() const { return second; }
};

int main() {
    int hours, minutes, seconds;
    char choice;

    do {
        std::cout << "\nEnter time values:" << std::endl;

        while (true) {
            std::cout << "Enter hours (0-23): ";
            if (!(std::cin >> hours)) {
                std::cout << "Invalid input. Please enter an integer for hours." << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            if (TimeFormatter::areHoursValid(hours)) break;
            std::cout << "Hours out of range. Please enter a value between 0 and 23." << std::endl;
        }

        while (true) {
            std::cout << "Enter minutes (0-59): ";
            if (!(std::cin >> minutes)) {
                std::cout << "Invalid input. Please enter an integer for minutes." << std::endl;
                std::cin.clear();
                continue;
            }
            if (TimeFormatter::areMinutesValid(minutes)) break;
            std::cout << "Minutes out of range. Please enter a value between 0 and 59." << std::endl;
        }

        while (true) {
            std::cout << "Enter seconds (0-59): ";
            if (!(std::cin >> seconds)) {
                std::cout << "Invalid input. Please enter an integer for seconds." << std::endl;
                std::cin.clear();
                continue;
            }
            if (TimeFormatter::areSecondsValid(seconds)) break;
            std::cout << "Seconds out of range. Please enter a value between 0 and 59." << std::endl;
        }

        TimeFormatter userTime(hours, minutes, seconds);

        std::cout << "\nTime display:" << std::endl;
        std::cout << "24-hour format: ";
        userTime.printInTwentyFourHourFormat();
        std::cout << "12-hour format: ";
        userTime.printInTwelveHourFormat();

        std::cout << "\nDo you want to enter another time? (y/n): ";
        std::cin >> choice;

        std::cin.clear();
        std::cin.ignore(10000, '\n');

    } while (choice == 'y' || choice == 'Y');

    return 0;
}