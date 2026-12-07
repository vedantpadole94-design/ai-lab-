// Problem 15: Examination Timetable Scheduling using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool checkSlot(int idx, int slot, const vector<int>& assign, const vector<vector<int>>& conflicts) {
    for (int other : conflicts[idx]) {
        if (assign[other] == slot) return false;
    }
    return true;
}

bool backtrack(int idx, const vector<string>& subjects, const vector<string>& slots,
               const vector<vector<int>>& conflicts, vector<int>& assign, int& step) {
    if (idx == static_cast<int>(subjects.size())) return true;

    cout << "Step " << ++step << " | Variable: " << subjects[idx]
         << " | Domain: [" << slots.front() << " .. " << slots.back() << "]\n";

    for (int s = 0; s < static_cast<int>(slots.size()); ++s) {
        bool ok = checkSlot(idx, s, assign, conflicts);
        cout << "  Try " << slots[s] << " -> Constraint Check: " << (ok ? "PASS" : "CONFLICT") << "\n";
        if (ok) {
            assign[idx] = s;
            cout << "  Assign: " << subjects[idx] << " = " << slots[s] << "\n";
            if (backtrack(idx + 1, subjects, slots, conflicts, assign, step)) return true;
            assign[idx] = -1;
            cout << "  Backtrack on " << subjects[idx] << "\n";
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 15: Examination Timetable (CSP)\n";
    cout << "====================================================\n\n";

    vector<string> subjects = {"AI", "CN", "DBMS", "OS", "ML"};
    vector<string> slots;
    for (int d = 1; d <= 3; ++d)
        for (int s = 1; s <= 4; ++s)
            slots.push_back("D" + to_string(d) + "-S" + to_string(s));

    vector<vector<int>> conflicts = {
        {2, 4}, {2, 3}, {0, 1}, {1, 4}, {0, 3}
    };
    vector<int> assign(subjects.size(), -1);
    int step = 0;

    if (backtrack(0, subjects, slots, conflicts, assign, step)) {
        cout << "\n--- FINAL EXAMINATION TIMETABLE ---\n";
        for (int i = 0; i < static_cast<int>(subjects.size()); ++i) {
            cout << "  " << left << setw(8) << subjects[i] << " -> " << slots[assign[i]] << "\n";
        }
    }
    return 0;
}
