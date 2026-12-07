// Practical No: 61
// Practical Title: College Timetable Generator using Search Algorithm
// Algorithm Used: Breadth-First Search (State-Space Search)
// Objective: Schedule 5 college courses across 4 time slots and 3 classrooms without faculty or student group conflicts.

#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

using namespace std;

struct Course {
    string name;
    string faculty;
    string group;
};

struct Assignment {
    int slot;
    int room;
};

struct SearchState {
    int nextCourse;
    vector<Assignment> schedule;
};

bool canAddCourse(int courseIdx, int slot, int room,
                  const vector<Assignment>& schedule, const vector<Course>& courses) {
    for (int i = 0; i < courseIdx; ++i) {
        if (schedule[i].slot == slot) {
            if (schedule[i].room == room) return false;
            if (courses[i].faculty == courses[courseIdx].faculty) return false;
            if (courses[i].group == courses[courseIdx].group) return false;
        }
    }
    return true;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 61\n";
    cout << "COLLEGE TIMETABLE GENERATOR (SEARCH)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Breadth-First Search (BFS State-Space Search)\n\n";

    vector<Course> courses = {
        {"AI", "Faculty A", "Group 1"},
        {"CN", "Faculty B", "Group 1"},
        {"DBMS", "Faculty A", "Group 2"},
        {"OS", "Faculty C", "Group 2"},
        {"ML", "Faculty B", "Group 3"}
    };

    vector<string> slots = {"Slot 1", "Slot 2", "Slot 3", "Slot 4"};
    vector<string> rooms = {"Room 101", "Room 102", "Room 103"};

    int n = static_cast<int>(courses.size());
    queue<SearchState> q;
    q.push({0, vector<Assignment>(n, {-1, -1})});

    int statesExplored = 0;
    bool found = false;
    vector<Assignment> solution;

    while (!q.empty()) {
        SearchState curr = q.front();
        q.pop();
        statesExplored++;

        if (curr.nextCourse == n) {
            solution = curr.schedule;
            found = true;
            break;
        }

        for (int s = 0; s < static_cast<int>(slots.size()); ++s) {
            for (int r = 0; r < static_cast<int>(rooms.size()); ++r) {
                if (canAddCourse(curr.nextCourse, s, r, curr.schedule, courses)) {
                    SearchState nextState = curr;
                    nextState.schedule[curr.nextCourse] = {s, r};
                    nextState.nextCourse++;
                    q.push(nextState);
                }
            }
        }
    }

    cout << "Search States Explored: " << statesExplored << "\n\n";
    if (found) {
        cout << left << setw(8) << "Course" << setw(12) << "Faculty"
             << setw(12) << "Group" << setw(10) << "Slot" << "Classroom\n";
        cout << "-----------------------------------------------------\n";
        for (int i = 0; i < n; ++i) {
            cout << left << setw(8) << courses[i].name
                 << setw(12) << courses[i].faculty
                 << setw(12) << courses[i].group
                 << setw(10) << slots[solution[i].slot]
                 << rooms[solution[i].room] << "\n";
        }
        cout << "\nVerification: Valid conflict-free timetable generated.\n";
    } else {
        cout << "No valid timetable found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
