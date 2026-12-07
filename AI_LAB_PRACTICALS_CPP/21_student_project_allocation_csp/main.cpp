// Practical No: 21
// Practical Title: Student Project Group Allocation using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Form student project groups covering required skills with no student in multiple projects.

#include <iostream>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Student {
    string name;
    vector<string> skills;
};

struct Project {
    string name;
    vector<string> requiredSkills;
};

bool coversSkills(const Student& a, const Student& b, const vector<string>& req) {
    set<string> combined(a.skills.begin(), a.skills.end());
    combined.insert(b.skills.begin(), b.skills.end());
    for (const string& s : req) {
        if (combined.find(s) == combined.end()) return false;
    }
    return true;
}

bool solveProjectCSP(int projIdx, int numProjs, vector<pair<int, int>>& assign,
                     const vector<vector<pair<int, int>>>& domains,
                     vector<bool>& usedStudent) {
    if (projIdx == numProjs) return true;

    for (const auto& grp : domains[projIdx]) {
        if (!usedStudent[grp.first] && !usedStudent[grp.second]) {
            assign[projIdx] = grp;
            usedStudent[grp.first] = true;
            usedStudent[grp.second] = true;
            if (solveProjectCSP(projIdx + 1, numProjs, assign, domains, usedStudent)) return true;
            usedStudent[grp.first] = false;
            usedStudent[grp.second] = false;
            assign[projIdx] = {-1, -1};
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 21\n";
    cout << "STUDENT PROJECT ALLOCATION (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Student> students = {
        {"S1_Aarav", {"Python", "ML"}},
        {"S2_Bhavna", {"Web", "UI"}},
        {"S3_Chetan", {"Database", "Python"}},
        {"S4_Diya", {"Security", "Networking"}},
        {"S5_Eshan", {"ML", "Database"}},
        {"S6_Farah", {"Web", "Cloud"}},
        {"S7_Gaurav", {"Networking", "Python"}},
        {"S8_Hina", {"UI", "Cloud"}}
    };

    vector<Project> projects = {
        {"Project_1_AI_Chatbot", {"Python", "ML"}},
        {"Project_2_ECommerce", {"Web", "Database"}},
        {"Project_3_NetGuard", {"Security", "Networking"}},
        {"Project_4_CloudDash", {"UI", "Cloud"}}
    };

    int np = static_cast<int>(projects.size());
    int ns = static_cast<int>(students.size());
    vector<vector<pair<int, int>>> domains(np);

    for (int p = 0; p < np; ++p) {
        for (int i = 0; i < ns; ++i) {
            for (int j = i + 1; j < ns; ++j) {
                if (coversSkills(students[i], students[j], projects[p].requiredSkills)) {
                    domains[p].push_back({i, j});
                }
            }
        }
    }

    vector<pair<int, int>> assign(np, {-1, -1});
    vector<bool> usedStudent(ns, false);

    if (solveProjectCSP(0, np, assign, domains, usedStudent)) {
        cout << "--- ALLOCATED PROJECT GROUPS ---\n";
        for (int p = 0; p < np; ++p) {
            int s1 = assign[p].first;
            int s2 = assign[p].second;
            cout << "  " << projects[p].name << " -> ("
                 << students[s1].name << ", " << students[s2].name << ")\n";
        }
        cout << "\nConstraint Verification: PASSED (Skills covered & all students unique)\n";
    } else {
        cout << "No valid student project allocation found.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
