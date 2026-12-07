// Problem 62: College Timetable Generator using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Course { string name, faculty, group; };

bool checkTimetable(int cIdx, int slot, int room, const vector<pair<int, int>>& assign,
                    const vector<Course>& courses, string& msg) {
    for (int i = 0; i < cIdx; ++i) {
        if (assign[i].first == slot) {
            if (assign[i].second == room) { msg = "FAIL (room clash with " + courses[i].name + ")"; return false; }
            if (courses[i].faculty == courses[cIdx].faculty) { msg = "FAIL (faculty clash)"; return false; }
            if (courses[i].group == courses[cIdx].group) { msg = "FAIL (student group clash)"; return false; }
        }
    }
    msg = "PASS";
    return true;
}

bool solveCSP(int idx, const vector<Course>& courses, const vector<string>& slots,
              const vector<string>& rooms, vector<pair<int, int>>& assign, int& step) {
    if (idx == static_cast<int>(courses.size())) return true;

    cout << "Step " << ++step << " | Variable: " << courses[idx].name
         << " (" << courses[idx].faculty << ", " << courses[idx].group
         << ") | Domain: 12 (Slot, Room) pairs\n";

    for (int s = 0; s < static_cast<int>(slots.size()); ++s) {
        for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
            string msg;
            bool ok = checkTimetable(idx, s, r, assign, courses, msg);
            cout << "  Try (" << slots[s] << ", " << rooms[r] << ") -> " << msg << "\n";
            if (ok) {
                assign[idx] = {s, r};
                cout << "  Assign: " << courses[idx].name << " = (" << slots[s] << ", " << rooms[r] << ")\n";
                if (solveCSP(idx + 1, courses, slots, rooms, assign, step)) return true;
                assign[idx] = {-1, -1};
            }
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 62: College Timetable Generator (CSP)\n";
    cout << "====================================================\n\n";

    vector<Course> courses = {
        {"AI", "Faculty A", "Group 1"},
        {"CN", "Faculty B", "Group 1"},
        {"DBMS", "Faculty A", "Group 2"},
        {"OS", "Faculty C", "Group 2"},
        {"ML", "Faculty B", "Group 3"}
    };
    vector<string> slots = {"Slot 1", "Slot 2", "Slot 3", "Slot 4"};
    vector<string> rooms = {"Room 101", "Room 102", "Room 103"};

    vector<pair<int, int>> assign(courses.size(), {-1, -1});
    int step = 0;

    if (solveCSP(0, courses, slots, rooms, assign, step)) {
        cout << "\n--- FINAL COLLEGE TIMETABLE ---\n";
        cout << left << setw(8) << "Course" << setw(12) << "Faculty" << setw(10) << "Group"
             << setw(9) << "Slot" << "Classroom\n";
        cout << "------------------------------------------------\n";
        for (int i = 0; i < static_cast<int>(courses.size()); ++i) {
            cout << left << setw(8) << courses[i].name << setw(12) << courses[i].faculty
                 << setw(10) << courses[i].group << setw(9) << slots[assign[i].first]
                 << rooms[assign[i].second] << "\n";
        }
    }
    return 0;
}
