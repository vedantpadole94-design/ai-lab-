// Practical No: 62
// Practical Title: College Timetable Generator using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Assign 5 college courses across 4 time slots and 3 classrooms using CSP backtracking.

#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Course {
    string name;
    string faculty;
    string group;
};

bool isTimetableConsistent(int courseIdx, int slot, int room,
                           const vector<pair<int, int>>& assign, const vector<Course>& courses) {
    for (int i = 0; i < courseIdx; ++i) {
        if (assign[i].first == slot) {
            if (assign[i].second == room) return false;
            if (courses[i].faculty == courses[courseIdx].faculty) return false;
            if (courses[i].group == courses[courseIdx].group) return false;
        }
    }
    return true;
}

bool solveTimetableCSP(int courseIdx, int numCourses,
                       const vector<pair<int, int>>& domain,
                       vector<pair<int, int>>& assign,
                       const vector<Course>& courses) {
    if (courseIdx == numCourses) return true;

    for (const auto& sr : domain) {
        if (isTimetableConsistent(courseIdx, sr.first, sr.second, assign, courses)) {
            assign[courseIdx] = sr;
            if (solveTimetableCSP(courseIdx + 1, numCourses, domain, assign, courses)) return true;
            assign[courseIdx] = {-1, -1};
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 62\n";
    cout << "COLLEGE TIMETABLE GENERATOR (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Course> courses = {
        {"AI", "Faculty A", "Group 1"},
        {"CN", "Faculty B", "Group 1"},
        {"DBMS", "Faculty A", "Group 2"},
        {"OS", "Faculty C", "Group 2"},
        {"ML", "Faculty B", "Group 3"}
    };

    vector<string> slots = {"Slot 1", "Slot 2", "Slot 3", "Slot 4"};
    vector<string> rooms = {"Room 101", "Room 102", "Room 103"};

    vector<pair<int, int>> domain;
    for (int s = 0; s < static_cast<int>(slots.size()); ++s) {
        for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
            domain.push_back({s, r});
        }
    }

    int n = static_cast<int>(courses.size());
    vector<pair<int, int>> assign(n, {-1, -1});

    if (solveTimetableCSP(0, n, domain, assign, courses)) {
        cout << left << setw(8) << "Course" << setw(12) << "Faculty"
             << setw(12) << "Group" << setw(10) << "Slot" << "Classroom\n";
        cout << "-----------------------------------------------------\n";
        for (int i = 0; i < n; ++i) {
            cout << left << setw(8) << courses[i].name
                 << setw(12) << courses[i].faculty
                 << setw(12) << courses[i].group
                 << setw(10) << slots[assign[i].first]
                 << rooms[assign[i].second] << "\n";
        }

        // Verify all pairwise constraints
        bool valid = true;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                if (assign[i].first == assign[j].first) {
                    if (assign[i].second == assign[j].second ||
                        courses[i].faculty == courses[j].faculty ||
                        courses[i].group == courses[j].group) {
                        valid = false;
                    }
                }
            }
        }
        cout << "\nConstraint Verification: " << (valid ? "PASSED (0 clashes)" : "FAILED") << "\n";
    } else {
        cout << "No valid timetable found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
