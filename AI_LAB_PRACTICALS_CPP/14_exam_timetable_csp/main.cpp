// Practical No: 14
// Practical Title: Examination Timetable Scheduling using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Schedule 5 subjects across 3 days (4 slots/day) so conflicting subjects never share a time slot.

#include <iomanip>
#include <iostream>
#include <map>
#include <string>
#include <vector>

using namespace std;

bool isSlotSafe(int subjIdx, int slotIdx, const vector<int>& assignment,
                const vector<vector<int>>& conflicts) {
    for (int other : conflicts[subjIdx]) {
        if (assignment[other] == slotIdx) {
            return false;
        }
    }
    return true;
}

bool solveExamCSP(int subjIdx, int numSubjects, int numSlots,
                  vector<int>& assignment, const vector<vector<int>>& conflicts) {
    if (subjIdx == numSubjects) return true;

    for (int s = 0; s < numSlots; ++s) {
        if (isSlotSafe(subjIdx, s, assignment, conflicts)) {
            assignment[subjIdx] = s;
            if (solveExamCSP(subjIdx + 1, numSubjects, numSlots, assignment, conflicts)) {
                return true;
            }
            assignment[subjIdx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 14\n";
    cout << "EXAMINATION TIMETABLE (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<string> subjects = {
        "Artificial Intelligence",
        "Computer Networks",
        "DBMS",
        "Operating Systems",
        "Machine Learning"
    };

    vector<string> slots;
    for (int d = 1; d <= 3; ++d) {
        for (int s = 1; s <= 4; ++s) {
            slots.push_back("Day " + to_string(d) + " - Slot " + to_string(s));
        }
    }

    // Adjacency list of subjects sharing common students
    vector<vector<int>> conflicts = {
        {2, 4}, // AI conflicts with DBMS, ML
        {2, 3}, // CN conflicts with DBMS, OS
        {0, 1}, // DBMS conflicts with AI, CN
        {1, 4}, // OS conflicts with CN, ML
        {0, 3}  // ML conflicts with AI, OS
    };

    int n = static_cast<int>(subjects.size());
    int m = static_cast<int>(slots.size());
    vector<int> assignment(n, -1);

    if (solveExamCSP(0, n, m, assignment, conflicts)) {
        cout << left << setw(28) << "Subject" << "Assigned Slot\n";
        cout << "------------------------------------------------\n";
        for (int i = 0; i < n; ++i) {
            cout << left << setw(28) << subjects[i] << slots[assignment[i]] << "\n";
        }

        // Verify constraints
        bool valid = true;
        for (int i = 0; i < n; ++i) {
            for (int j : conflicts[i]) {
                if (assignment[i] == assignment[j]) valid = false;
            }
        }
        cout << "\nConstraint Verification: " << (valid ? "PASSED (0 conflicts)" : "FAILED") << "\n";
    } else {
        cout << "No valid timetable found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
