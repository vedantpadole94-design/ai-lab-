// Problem 19: Airline Crew Assignment using CSP
// Algorithm: CSP Backtracking (prints Variable, Domain, Assignment, and Constraint Check at each step)

#include <algorithm>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Flight { string id; int start, end; string aircraft; };
struct Crew { string name, role; vector<string> qual; int avStart, avEnd, maxDuty; };

bool hasQual(const Crew& c, const string& ac) {
    return find(c.qual.begin(), c.qual.end(), ac) != c.qual.end();
}

bool checkCrew(int fIdx, int pIdx, int cIdx, const vector<pair<int, int>>& assign,
               const vector<Flight>& flights, const vector<Crew>& crew, string& reason) {
    const Flight& fl = flights[fIdx];
    int dur = fl.end - fl.start;
    int mem[2] = {pIdx, cIdx};
    for (int m : mem) {
        if (fl.start < crew[m].avStart || fl.end > crew[m].avEnd) {
            reason = "FAIL (" + crew[m].name + " unavailable)";
            return false;
        }
        int duty = dur;
        for (int i = 0; i < fIdx; ++i) {
            if (assign[i].first == m || assign[i].second == m) {
                if (max(fl.start, flights[i].start) < min(fl.end, flights[i].end)) {
                    reason = "FAIL (" + crew[m].name + " overlap with " + flights[i].id + ")";
                    return false;
                }
                duty += flights[i].end - flights[i].start;
            }
        }
        if (duty > crew[m].maxDuty) {
            reason = "FAIL (" + crew[m].name + " exceeds max duty hours)";
            return false;
        }
    }
    reason = "PASS";
    return true;
}

bool solveCrew(int fIdx, const vector<Flight>& flights, const vector<Crew>& crew,
               const vector<vector<pair<int, int>>>& domains, vector<pair<int, int>>& assign, int& step) {
    if (fIdx == static_cast<int>(flights.size())) return true;

    cout << "Step " << ++step << " | Variable: " << flights[fIdx].id
         << " | Domain Size: " << domains[fIdx].size() << " eligible pairs\n";

    for (auto [p, c] : domains[fIdx]) {
        string reason;
        bool ok = checkCrew(fIdx, p, c, assign, flights, crew, reason);
        cout << "  Try (" << crew[p].name << ", " << crew[c].name << ") -> " << reason << "\n";
        if (ok) {
            assign[fIdx] = {p, c};
            cout << "  Assign: " << flights[fIdx].id << " = (" << crew[p].name << ", " << crew[c].name << ")\n";
            if (solveCrew(fIdx + 1, flights, crew, domains, assign, step)) return true;
            assign[fIdx] = {-1, -1};
        }
    }
    return false;
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 19: Airline Crew Assignment (CSP)\n";
    cout << "====================================================\n\n";

    vector<Flight> flights = {
        {"FL_101", 8, 11, "A320"}, {"FL_102", 10, 13, "B737"},
        {"FL_103", 12, 15, "A320"}, {"FL_104", 14, 17, "B737"}
    };
    vector<Crew> crew = {
        {"Pilot_1", "Pilot", {"A320", "B737"}, 7, 18, 7},
        {"Pilot_2", "Pilot", {"B737"}, 9, 18, 6},
        {"Pilot_3", "Pilot", {"A320"}, 7, 16, 6},
        {"Cabin_A", "Cabin", {"A320", "B737"}, 7, 18, 7},
        {"Cabin_B", "Cabin", {"A320", "B737"}, 8, 17, 6},
        {"Cabin_C", "Cabin", {"B737"}, 10, 18, 6}
    };

    vector<vector<pair<int, int>>> domains(flights.size());
    for (int f = 0; f < static_cast<int>(flights.size()); ++f) {
        for (int p = 0; p < static_cast<int>(crew.size()); ++p) {
            if (crew[p].role != "Pilot" || !hasQual(crew[p], flights[f].aircraft)) continue;
            for (int c = 0; c < static_cast<int>(crew.size()); ++c) {
                if (crew[c].role != "Cabin" || !hasQual(crew[c], flights[f].aircraft)) continue;
                domains[f].push_back({p, c});
            }
        }
    }

    vector<pair<int, int>> assign(flights.size(), {-1, -1});
    int step = 0;
    if (solveCrew(0, flights, crew, domains, assign, step)) {
        cout << "\n--- VALID CREW ROSTER ---\n";
        for (int f = 0; f < static_cast<int>(flights.size()); ++f) {
            cout << "  " << flights[f].id << " (" << flights[f].start << "-" << flights[f].end << "h) -> "
                 << crew[assign[f].first].name << " & " << crew[assign[f].second].name << "\n";
        }
    }
    return 0;
}
