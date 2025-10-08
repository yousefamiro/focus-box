#include <iostream>
#include <windows.h>
#include <cstdlib>
#include <ctime>
using namespace std;

void Times(int &hours, int &min, int &sec) {
    cout << "Hours: ";
    cin >> hours;
    cout << "Minutes: ";
    cin >> min;
    cout << "Seconds: ";
    cin >> sec;

    while (true) {
        system("cls");
        cout << hours << ":" << min << ":" << sec << endl;
        Sleep(1000);
        sec++;

        if (sec > 59) {
            min++;
            sec = 0;
        }
        if (min > 59) {
            hours++;
            min = 0;
        }
        if (hours > 23) {
            hours = 0;
        }
    }
}

void pomodoro(int &hours, int &min, int &sec) {
    cout << "Enter focus time:\n";
    cout << "Hours: ";
    cin >> hours;
    cout << "Minutes: ";
    cin >> min;
    cout << "Seconds: ";
    cin >> sec;

    while (true) {
        system("cls");
        if (sec == 0 && min == 0 && hours == 0) {
            cout << "Time Finished!\n";
            Sleep(2000);
            break;
        }

        cout << hours << ":" << min << ":" << sec << endl;
        Sleep(1000);
        sec--;

        if (sec < 0) {
            min--;
            sec = 59;
        }
        if (min < 0 && hours > 0) {
            hours--;
            min = 59;
        }
        if (hours < 0) {
            break;
        }
    }
}

int RandomNumber(int from, int to) {
    if (from > to){ 
        swap(from, to);
        }  
  return rand() % (to - from + 1) + from;
}

int main() {
    srand((unsigned)time(NULL));
    int hours, min, sec;
    int choose;

    while (true) {
        system("cls");
        cout << "===============================\n";
        cout << "1. Show Time Counter\n";
        cout << "2. Pomodoro Timer\n";
        cout << "3. Random Number Generator\n";
        cout << "0. Exit\n";
        cout << "===============================\n";
        cout << "Enter your choice: ";
        cin >> choose;

        switch (choose) {
        case 1:
            Times(hours, min, sec);
            break;
        case 2:
            pomodoro(hours, min, sec);
            break;
        case 3: {
            int from, to;
            cout << "Enter range (from to): ";
            cin >> from >> to;
            int Result = RandomNumber(from, to);
            cout << "Random Number is: " << Result << endl;
            Sleep(2000);
            break;
        }
        case 0:
            cout << "Goodbye\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
            Sleep(1000);
        }
    }
}
