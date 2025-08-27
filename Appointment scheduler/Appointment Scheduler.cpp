#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <limits>
using namespace std;

struct Date { int day, month, year; };
struct Appointment {
    int id;
    string name, purpose;
    Date date;
};

Appointment schedule[50];    // global storage
int countAppts = 0;          // global counter 

int generateId() {
    return 1000 + rand() % 9000;
}

static inline void clearNewline() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void addAppointment() {
    if (countAppts >= 50) {
        cout << "Schedule is full.\n";
        return;
    }
    Appointment a;

    // If you just read a numeric menu choice before this, clear the newline:
    clearNewline();

    cout << "Enter name: ";
    getline(cin, a.name);

    cout << "Enter Date (DD MM YYYY): ";
    cin >> a.date.day >> a.date.month >> a.date.year;

    clearNewline();
    cout << "Enter purpose: ";
    getline(cin, a.purpose);

    a.id = generateId();
    cout << "Assigned ID: " << a.id << "\n";

    schedule[countAppts++] = a;      // << use the same counter name everywhere
    cout << "Appointment saved!\n\n";
}

void displayMenuAndGetChoice(int& choice) {
    cout << "-----Menu-----\n"
        << "1. Add appointment\n"
        << "2. View appointment by date\n"
        << "3. Exit\n"
        << "Please select: ";
    cin >> choice;
}

void viewByDate() {
    if (countAppts == 0) {
        cout << "No appointments yet.\n\n";
        return;
    }

    Date q;
    cout << "Enter Date to view (DD MM YYYY): ";
    cin >> q.day >> q.month >> q.year;

    bool any = false;
    for (int i = 0; i < countAppts; ++i) {
        if (schedule[i].date.day == q.day &&
            schedule[i].date.month == q.month &&
            schedule[i].date.year == q.year) {
            any = true;
            cout << "ID: " << schedule[i].id
                << " | Name: " << schedule[i].name
                << " | Purpose: " << schedule[i].purpose << "\n";
        }
    }
    if (!any) cout << "No appointments for that date.\n";
    cout << "\n";
}

int main() {
    srand(static_cast<unsigned>(time(nullptr)));

    while (true) {
        int choice = 0;
        displayMenuAndGetChoice(choice);

        if (choice == 1) {
            addAppointment();
        }
        else if (choice == 2) {
            viewByDate();
        }
        else if (choice == 3) {
            cout << "Exiting.\n";
            break;
        }
        else {
            cout << "Invalid choice. Try again.\n\n";
            if (!cin) { cin.clear(); clearNewline(); }
        }
    }
    return 0;
}