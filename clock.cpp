#include <iostream>
#include <chrono>
#include <thread>
#include <iomanip>
#include <ctime>
#include <cstdlib> // for system()

using namespace std;

void clearScreen() {
    #ifdef _WIN32
        system("cls");
    #else
        system("clear");
    #endif
}

string getGreeting(int hour) {
    if (hour >= 5 && hour < 12) {
        return "Good Morning";
    } else if (hour >= 12 && hour < 17) {
        return "Good Afternoon";
    } else if (hour >= 17 && hour < 21) {
        return "Good Evening";
    } else {
        return "Good Night";
    }
}

tm getTimeWithOffset(int offsetHours, int offsetMinutes = 0) {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm *timeinfo = gmtime(&now_time);

    timeinfo->tm_hour += offsetHours;
    timeinfo->tm_min += offsetMinutes;

    mktime(timeinfo); // Normalize

    return *timeinfo;
}

void displayTimeZone(const string& label, const tm& timeinfo) {
    int hour24 = timeinfo.tm_hour;
    int minute = timeinfo.tm_min;
    int second = timeinfo.tm_sec;

    string am_pm = (hour24 >= 12) ? "PM" : "AM";
    int hour12 = hour24 % 12;
    if (hour12 == 0) hour12 = 12;

    cout << "  " << label << " : "
         << setw(2) << setfill('0') << hour12 << ":"
         << setw(2) << setfill('0') << minute << ":"
         << setw(2) << setfill('0') << second << " " << am_pm << endl;
}

int main() {
    const char* weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};

    while (true) {
        // Base UTC time
        auto now = chrono::system_clock::now();
        time_t now_time = chrono::system_clock::to_time_t(now);
        tm *utc_tm = gmtime(&now_time);

        // IST = UTC + 5:30
        tm ist = getTimeWithOffset(5, 30);

        // US Eastern Time = UTC - 4 (approx, not accounting for DST)
        tm est = getTimeWithOffset(-4);

        // Europe (CET/CEST) = UTC + 2 (approx, not accounting for DST)
        tm cet = getTimeWithOffset(2);

        // Greeting based on IST hour
        string greeting = getGreeting(ist.tm_hour);

        clearScreen();

        cout << "======================================" << endl;
        cout << "       😊  HAVE A NICE DAY 😊                         " << endl;
        cout << "======================================" << endl;
        cout << "  " << greeting << "!" << endl;
        cout << "  Day  : " << weekdays[ist.tm_wday] << endl;
        cout << "  Date : " << setw(2) << setfill('0') << ist.tm_mday << "/"
             << setw(2) << setfill('0') << (ist.tm_mon + 1) << "/" << (ist.tm_year + 1900) << endl;
        cout << "======================================" << endl;

        displayTimeZone("👉India (IST)", ist);
        displayTimeZone("👉USA (Eastern)", est);
        displayTimeZone("👉Europe (CET)", cet);

        cout << "======================================" << endl;

        this_thread::sleep_for(chrono::seconds(1));
    }

    return 0;
}
