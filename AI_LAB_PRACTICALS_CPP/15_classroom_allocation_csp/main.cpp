// Practical No: 15
// Practical Title: Classroom Allocation System using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Allocate classrooms to courses meeting capacity and single-course-per-room constraints.

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Room {
    string name;
    int capacity;
};

struct Course {
    string name;
    int strength;
};

bool isRoomValid(int courseIdx, int roomIdx, const vector<int>& assignment,
                 const vector<Course>& courses, const vector<Room>& rooms) {
    if (rooms[roomIdx].capacity < courses[courseIdx].strength) return false;
    for (int i = 0; i < courseIdx; ++i) {
        if (assignment[i] == roomIdx) return false;
    }
    return true;
}

bool solveClassroomCSP(int courseIdx, int numCourses, vector<int>& assignment,
                       const vector<Course>& courses, const vector<Room>& rooms) {
    if (courseIdx == numCourses) return true;

    for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
        if (isRoomValid(courseIdx, r, assignment, courses, rooms)) {
            assignment[courseIdx] = r;
            if (solveClassroomCSP(courseIdx + 1, numCourses, assignment, courses, rooms)) {
                return true;
            }
            assignment[courseIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 15\n";
    cout << "CLASSROOM ALLOCATION SYSTEM (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Room> rooms = {
        {"Room_101", 40},
        {"Room_102", 50},
        {"Room_103", 60},
        {"Room_104", 80},
        {"Room_105", 100}
    };

    vector<Course> courses = {
        {"CS301_AI", 55},
        {"CS302_CN", 45},
        {"CS303_DBMS", 75},
        {"CS304_OS", 35},
        {"CS305_ML", 90},
        {"CS306_SE", 40}
    };

    cout << "--- CASE 1: 6 Courses in 5 Classrooms Simultaneously ---\n";
    vector<int> assign6(courses.size(), -1);
    if (!solveClassroomCSP(0, static_cast<int>(courses.size()), assign6, courses, rooms)) {
        cout << "Result: NO VALID SIMULTANEOUS ALLOCATION EXISTS.\n";
        cout << "Reason: By Pigeonhole Principle, 6 courses cannot occupy 5 rooms at the same time.\n\n";
    }

    cout << "--- CASE 2: Valid Allocation for 5 Concurrent Courses ---\n";
    int concurrent = 5;
    vector<int> assign5(concurrent, -1);
    if (solveClassroomCSP(0, concurrent, assign5, courses, rooms)) {
        cout << left << setw(14) << "Course" << setw(10) << "Students"
             << setw(14) << "Room" << "Capacity\n";
        cout << "------------------------------------------------\n";
        for (int i = 0; i < concurrent; ++i) {
            int r = assign5[i];
            cout << left << setw(14) << courses[i].name
                 << setw(10) << courses[i].strength
                 << setw(14) << rooms[r].name
                 << rooms[r].capacity << "\n";
        }
        cout << "\nRemaining Course (Next Slot): " << courses[5].name
             << " (" << courses[5].strength << " students)\n";
        cout << "Constraint Verification: PASSED\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
