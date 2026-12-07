// Problem 22: Student Project Group Allocation using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Student { string name; vector<string> skills; };
struct Project { string name; vector<string> req; };

bool coversSkills(const Student& a, const Student& b, const vector<string>& req) {
    set<string> s(a.skills.begin(), a.skills.end());
    s.insert(b.skills.begin(), b.skills.end());
    for (const string& r : req) if (!s.count(r)) return false;
    return true;
}

bool solveProj(int idx, const vector<Project>& projs, const vector<Student>& studs,
               const vector<vector<pair<int, int>>>& domains,
               vector<pair<int, int>>& assign, vector<bool>& used, int& step) {
    if (idx == static_cast<int>(projs.size())) return true;
    cout << "Step " << ++step << " | Variable: " << projs[idx].name
         << " | Domain Size: " << domains[idx].size() << " eligible pairs\n";

    for (auto [s1, s2] : domains[idx]) {
        bool ok = (!used[s1] && !used[s2]);
        cout << "  Try (" << studs[s1].name << ", " << studs[s2].name << ") -> "
             << (ok ? "PASS (students available)" : "FAIL (student already assigned)") << "\n";
        if (ok) {
            assign[idx] = {s1, s2};
            used[s1] = used[s2] = true;
            cout << "  Assign: " << projs[idx].name << " = (" << studs[s1].name << ", " << studs[s2].name << ")\n";
            if (solveProj(idx + 1, projs, studs, domains, assign, used, step)) return true;
            used[s1] = used[s2] = false;
            assign[idx] = {-1, -1};
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 22: Student Project Group Allocation (CSP)\n";
    cout << "====================================================\n\n";

    vector<Student> studs = {
        {"Aarav", {"Python", "ML"}}, {"Bhavna", {"Web", "UI"}},
        {"Chetan", {"Database", "Python"}}, {"Diya", {"Security", "Networking"}},
        {"Eshan", {"ML", "Database"}}, {"Farah", {"Web", "Cloud"}},
        {"Gaurav", {"Networking", "Python"}}, {"Hina", {"UI", "Cloud"}}
    };
    vector<Project> projs = {
        {"AI_Chatbot", {"Python", "ML"}}, {"ECommerce", {"Web", "Database"}},
        {"NetGuard", {"Security", "Networking"}}, {"CloudDash", {"UI", "Cloud"}}
    };

    vector<vector<pair<int, int>>> domains(projs.size());
    for (int p = 0; p < static_cast<int>(projs.size()); ++p) {
        for (int i = 0; i < static_cast<int>(studs.size()); ++i)
            for (int j = i + 1; j < static_cast<int>(studs.size()); ++j)
                if (coversSkills(studs[i], studs[j], projs[p].req)) domains[p].push_back({i, j});
    }

    vector<pair<int, int>> assign(projs.size(), {-1, -1});
    vector<bool> used(studs.size(), false);
    int step = 0;

    if (solveProj(0, projs, studs, domains, assign, used, step)) {
        cout << "\n--- VALID PROJECT ALLOCATION ---\n";
        for (int p = 0; p < static_cast<int>(projs.size()); ++p) {
            cout << "  " << projs[p].name << " -> (" << studs[assign[p].first].name
                 << ", " << studs[assign[p].second].name << ")\n";
        }
    }
    return 0;
}
