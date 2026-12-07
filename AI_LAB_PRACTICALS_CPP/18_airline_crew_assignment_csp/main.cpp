// Practical No: 18
// Practical Title: Airline Crew Assignment using CSP
// Algorithm Used: Constraint Satisfaction Problem (Backtracking)
// Objective: Assign qualified pilots and cabin crew to flights preventing overlap and obeying availability & duty-hour limits.

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Flight {
    string id;
    int start;
    int end;
    string aircraft;
};

struct CrewMember {
    string name;
    string role;
    vector<string> qualified;
    int availStart;
    int availEnd;
    int maxDuty;
};

bool isQualified(const CrewMember& c, const string& aircraft) {
    return find(c.qualified.begin(), c.qualified.end(), aircraft) != c.qualified.end();
}

bool flightsOverlap(const Flight& a, const Flight& b) {
    return max(a.start, b.start) < min(a.end, b.end);
}

bool isAssignmentValid(int fIdx, int pilotIdx, int cabinIdx,
                       const vector<pair<int, int>>& assignment,
                       const vector<Flight>& flights,
                       const vector<CrewMember>& crew) {
    const Flight& fl = flights[fIdx];
    int dur = fl.end - fl.start;
    int members[2] = {pilotIdx, cabinIdx};

    for (int m : members) {
        if (fl.start < crew[m].availStart || fl.end > crew[m].availEnd) return false;
        int totalDuty = dur;
        for (int prev = 0; prev < fIdx; ++prev) {
            if (assignment[prev].first == m || assignment[prev].second == m) {
                if (flightsOverlap(fl, flights[prev])) return false;
                totalDuty += (flights[prev].end - flights[prev].start);
            }
        }
        if (totalDuty > crew[m].maxDuty) return false;
    }
    return true;
}

bool solveCrewCSP(int fIdx, int numFlights, vector<pair<int, int>>& assignment,
                  const vector<vector<pair<int, int>>>& domains,
                  const vector<Flight>& flights, const vector<CrewMember>& crew) {
    if (fIdx == numFlights) return true;

    for (const auto& combo : domains[fIdx]) {
        if (isAssignmentValid(fIdx, combo.first, combo.second, assignment, flights, crew)) {
            assignment[fIdx] = combo;
            if (solveCrewCSP(fIdx + 1, numFlights, assignment, domains, flights, crew)) {
                return true;
            }
            assignment[fIdx] = {-1, -1};
        }
    }
    return false;
}

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 18\n";
    cout << "AIRLINE CREW ASSIGNMENT (CSP)\n";
    cout << "========================================\n\n";
    cout << "Algorithm: CSP Backtracking\n\n";

    vector<Flight> flights = {
        {"FL_101", 8, 11, "A320"},
        {"FL_102", 10, 13, "B737"},
        {"FL_103", 12, 15, "A320"},
        {"FL_104", 14, 17, "B737"}
    };

    vector<CrewMember> crew = {
        {"Pilot_1", "Pilot", {"A320", "B737"}, 7, 18, 7},
        {"Pilot_2", "Pilot", {"B737"}, 9, 18, 6},
        {"Pilot_3", "Pilot", {"A320"}, 7, 16, 6},
        {"Cabin_A", "Cabin", {"A320", "B737"}, 7, 18, 7},
        {"Cabin_B", "Cabin", {"A320", "B737"}, 8, 17, 6},
        {"Cabin_C", "Cabin", {"B737"}, 10, 18, 6}
    };

    int nf = static_cast<int>(flights.size());
    int nc = static_cast<int>(crew.size());
    vector<vector<pair<int, int>>> domains(nf);

    for (int f = 0; f < nf; ++f) {
        for (int p = 0; p < nc; ++p) {
            if (crew[p].role != "Pilot" || !isQualified(crew[p], flights[f].aircraft)) continue;
            for (int c = 0; c < nc; ++c) {
                if (crew[c].role != "Cabin" || !isQualified(crew[c], flights[f].aircraft)) continue;
                domains[f].push_back({p, c});
            }
        }
    }

    vector<pair<int, int>> assignment(nf, {-1, -1});
    if (solveCrewCSP(0, nf, assignment, domains, flights, crew)) {
        cout << left << setw(10) << "Flight" << setw(10) << "Window"
             << setw(10) << "Aircraft" << setw(12) << "Pilot" << "Cabin Crew\n";
        cout << "--------------------------------------------------------\n";
        for (int f = 0; f < nf; ++f) {
            string win = to_string(flights[f].start) + "-" + to_string(flights[f].end) + "h";
            cout << left << setw(10) << flights[f].id << setw(10) << win
                 << setw(10) << flights[f].aircraft
                 << setw(12) << crew[assignment[f].first].name
                 << crew[assignment[f].second].name << "\n";
        }
        cout << "\nConstraint Verification: PASSED (Qualifications, overlaps, availability & duty hours satisfied)\n";
    } else {
        cout << "No valid crew assignment exists.\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
