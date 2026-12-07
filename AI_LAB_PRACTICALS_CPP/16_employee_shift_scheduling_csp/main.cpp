// Practical No: 16
// Practical Title: Hospital Employee Shift Scheduling using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Assign employees to Morning, Afternoon, and Night shifts respecting availability and minimum staffing.

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool canMeetMinimums(const vector<int>& assignment, int numEmps,
                     const vector<int>& minStaff) {
    vector<int> counts(3, 0);
    int unassigned = 0;
    for (int i = 0; i < numEmps; ++i) {
        if (assignment[i] == -1) unassigned++;
        else counts[assignment[i]]++;
    }
    int needed = 0;
    for (int s = 0; s < 3; ++s) {
        if (counts[s] < minStaff[s]) needed += (minStaff[s] - counts[s]);
    }
    return needed <= unassigned;
}

bool solveShiftCSP(int empIdx, int numEmps, vector<int>& assignment,
                   const vector<vector<int>>& availability, const vector<int>& minStaff) {
    if (!canMeetMinimums(assignment, numEmps, minStaff)) return false;
    if (empIdx == numEmps) return true;

    for (int shift : availability[empIdx]) {
        assignment[empIdx] = shift;
        if (solveShiftCSP(empIdx + 1, numEmps, assignment, availability, minStaff)) {
            return true;
        }
        assignment[empIdx] = -1;
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 16\n";
    cout << "EMPLOYEE SHIFT SCHEDULING (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking with Staffing Pruning\n\n";

    vector<string> shiftNames = {"Morning", "Afternoon", "Night"};
    vector<int> minStaff = {2, 2, 2}; // 0=Morning, 1=Afternoon, 2=Night

    vector<string> employees = {
        "Emp_1_Alice", "Emp_2_Bob", "Emp_3_Carol",
        "Emp_4_Dave", "Emp_5_Eve", "Emp_6_Frank"
    };

    // Available shift indices per employee
    vector<vector<int>> availability = {
        {0, 1},    // Alice
        {1, 2},    // Bob
        {0, 2},    // Carol
        {0, 1},    // Dave
        {2},       // Eve
        {0, 1, 2}  // Frank
    };

    int n = static_cast<int>(employees.size());
    vector<int> assignment(n, -1);

    if (solveShiftCSP(0, n, assignment, availability, minStaff)) {
        cout << "--- VALID SHIFT SCHEDULE ---\n";
        for (int s = 0; s < 3; ++s) {
            cout << "  " << shiftNames[s] << " (Min " << minStaff[s] << "): ";
            int cnt = 0;
            for (int i = 0; i < n; ++i) {
                if (assignment[i] == s) {
                    if (cnt > 0) cout << ", ";
                    cout << employees[i];
                    cnt++;
                }
            }
            cout << " [Total: " << cnt << "]\n";
        }
        cout << "\nConstraint Verification: PASSED (Availability & min staffing satisfied)\n";
    } else {
        cout << "No valid shift schedule satisfies all constraints.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
