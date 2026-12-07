// Problem 20: Manufacturing Job Shop Scheduling using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct Op { string name, machine; int dur, prev; };

bool checkStart(int idx, int st, const vector<int>& assign, const vector<Op>& ops, string& msg) {
    if (ops[idx].prev != -1 && st < assign[ops[idx].prev] + ops[ops[idx].prev].dur) {
        msg = "FAIL (precedence: must start >= " + to_string(assign[ops[idx].prev] + ops[ops[idx].prev].dur) + ")";
        return false;
    }
    for (int i = 0; i < idx; ++i) {
        if (ops[i].machine == ops[idx].machine &&
            max(st, assign[i]) < min(st + ops[idx].dur, assign[i] + ops[i].dur)) {
            msg = "FAIL (machine " + ops[idx].machine + " busy)";
            return false;
        }
    }
    msg = "PASS";
    return true;
}

bool solveJob(int idx, int maxT, const vector<Op>& ops, vector<int>& assign, int& step) {
    if (idx == static_cast<int>(ops.size())) return true;
    int maxStart = maxT - ops[idx].dur;
    cout << "Step " << ++step << " | Variable: " << ops[idx].name
         << " (Machine=" << ops[idx].machine << ", Dur=" << ops[idx].dur
         << ") | Domain: [0.." << maxStart << "]\n";

    for (int t = 0; t <= maxStart; ++t) {
        string msg;
        bool ok = checkStart(idx, t, assign, ops, msg);
        cout << "  Try start=" << t << " -> " << msg << "\n";
        if (ok) {
            assign[idx] = t;
            cout << "  Assign: " << ops[idx].name << " = " << t << "\n";
            if (solveJob(idx + 1, maxT, ops, assign, step)) return true;
            assign[idx] = -1;
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 20: Job Shop Scheduling (CSP)\n";
    cout << "====================================================\n\n";

    vector<Op> ops = {
        {"J1_Op1", "M1", 3, -1}, {"J1_Op2", "M2", 2, 0},
        {"J2_Op1", "M2", 4, -1}, {"J2_Op2", "M3", 3, 2},
        {"J3_Op1", "M1", 2, -1}, {"J3_Op2", "M3", 2, 4}
    };
    vector<int> assign(ops.size(), -1);
    int step = 0;
    if (solveJob(0, 10, ops, assign, step)) {
        cout << "\n--- VALID JOB SCHEDULE ---\n";
        for (int i = 0; i < static_cast<int>(ops.size()); ++i) {
            cout << "  " << ops[i].name << " [" << ops[i].machine << "]: "
                 << assign[i] << " -> " << (assign[i] + ops[i].dur) << "\n";
        }
    }
    return 0;
}
