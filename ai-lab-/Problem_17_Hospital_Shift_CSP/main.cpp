// Problem 17: Hospital Employee Shift Scheduling using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool canSatisfyMinStaff(const vector<int>& assign, int n, const vector<int>& minStaff) {
    vector<int> cnt(3, 0);
    int rem = 0;
    for (int i = 0; i < n; ++i) {
        if (assign[i] == -1) rem++;
        else cnt[assign[i]]++;
    }
    int needed = 0;
    for (int s = 0; s < 3; ++s) if (cnt[s] < minStaff[s]) needed += minStaff[s] - cnt[s];
    return needed <= rem;
}

bool solveShift(int idx, const vector<string>& emps, const vector<string>& shifts,
                const vector<vector<int>>& avail, const vector<int>& minStaff,
                vector<int>& assign, int& step) {
    if (idx == static_cast<int>(emps.size())) return canSatisfyMinStaff(assign, idx, minStaff);

    cout << "Step " << ++step << " | Variable: " << emps[idx] << " | Domain: [";
    for (int i = 0; i < static_cast<int>(avail[idx].size()); ++i) {
        if (i > 0) cout << ", ";
        cout << shifts[avail[idx][i]];
    }
    cout << "]\n";

    for (int s : avail[idx]) {
        assign[idx] = s;
        bool ok = canSatisfyMinStaff(assign, static_cast<int>(emps.size()), minStaff);
        cout << "  Try " << shifts[s] << " -> Min-Staffing Lookahead: " << (ok ? "PASS" : "FAIL") << "\n";
        if (ok) {
            cout << "  Assign: " << emps[idx] << " = " << shifts[s] << "\n";
            if (solveShift(idx + 1, emps, shifts, avail, minStaff, assign, step)) return true;
        }
        assign[idx] = -1;
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 17: Hospital Employee Shift Scheduling (CSP)\n";
    cout << "====================================================\n\n";

    vector<string> shifts = {"Morning", "Afternoon", "Night"};
    vector<int> minStaff = {2, 2, 2};
    vector<string> emps = {"Alice", "Bob", "Carol", "Dave", "Eve", "Frank"};
    vector<vector<int>> avail = {{0, 1}, {1, 2}, {0, 2}, {0, 1}, {2}, {0, 1, 2}};
    vector<int> assign(emps.size(), -1);
    int step = 0;

    if (solveShift(0, emps, shifts, avail, minStaff, assign, step)) {
        cout << "\n--- VALID SHIFT SCHEDULE ---\n";
        for (int s = 0; s < 3; ++s) {
            cout << "  " << shifts[s] << ": ";
            for (int i = 0; i < static_cast<int>(emps.size()); ++i) {
                if (assign[i] == s) cout << emps[i] << " ";
            }
            cout << "\n";
        }
    }
    return 0;
}
