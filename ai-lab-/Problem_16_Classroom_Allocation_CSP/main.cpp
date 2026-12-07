// Problem 16: Classroom Allocation System using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Room { string name; int cap; };
struct Course { string name; int students; };

bool checkRoom(int cIdx, int rIdx, const vector<int>& assign,
               const vector<Course>& courses, const vector<Room>& rooms, string& reason) {
    if (rooms[rIdx].cap < courses[cIdx].students) {
        reason = "FAIL (capacity " + to_string(rooms[rIdx].cap) + " < " + to_string(courses[cIdx].students) + ")";
        return false;
    }
    for (int i = 0; i < cIdx; ++i) {
        if (assign[i] == rIdx) {
            reason = "FAIL (room already occupied by " + courses[i].name + ")";
            return false;
        }
    }
    reason = "PASS";
    return true;
}

bool solveCSP(int cIdx, int limit, const vector<Course>& courses, const vector<Room>& rooms,
              vector<int>& assign, int& step) {
    if (cIdx == limit) return true;

    cout << "Step " << ++step << " | Variable: " << courses[cIdx].name
         << " (Strength=" << courses[cIdx].students << ") | Domain: [Room_101..Room_105]\n";

    for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
        string reason;
        bool ok = checkRoom(cIdx, r, assign, courses, rooms, reason);
        cout << "  Try " << rooms[r].name << " (Cap=" << rooms[r].cap << ") -> " << reason << "\n";
        if (ok) {
            assign[cIdx] = r;
            cout << "  Assign: " << courses[cIdx].name << " = " << rooms[r].name << "\n";
            if (solveCSP(cIdx + 1, limit, courses, rooms, assign, step)) return true;
            assign[cIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 16: Classroom Allocation System (CSP)\n";
    cout << "====================================================\n\n";

    vector<Room> rooms = {{"Room_101", 40}, {"Room_102", 50}, {"Room_103", 60}, {"Room_104", 80}, {"Room_105", 100}};
    vector<Course> courses = {{"CS301_AI", 55}, {"CS302_CN", 45}, {"CS303_DBMS", 75}, {"CS304_OS", 35}, {"CS305_ML", 90}, {"CS306_SE", 40}};

    cout << "--- CASE 1: 6 Simultaneous Courses in 5 Rooms ---\n";
    vector<int> assign6(6, -1);
    int step = 0;
    if (!solveCSP(0, 6, courses, rooms, assign6, step)) {
        cout << "Result: Unsatisfiable (6 concurrent courses cannot fit into 5 rooms simultaneously).\n\n";
    }

    cout << "--- CASE 2: 5 Concurrent Courses in 5 Rooms ---\n";
    vector<int> assign5(5, -1);
    step = 0;
    if (solveCSP(0, 5, courses, rooms, assign5, step)) {
        cout << "\n--- FINAL CLASSROOM ALLOCATION ---\n";
        for (int i = 0; i < 5; ++i) {
            cout << "  " << left << setw(12) << courses[i].name << " -> " << rooms[assign5[i]].name
                 << " (Cap " << rooms[assign5[i]].cap << " >= " << courses[i].students << ")\n";
        }
        cout << "  Next Slot: " << courses[5].name << "\n";
    }
    return 0;
}
