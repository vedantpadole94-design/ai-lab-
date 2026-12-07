// Problem 13: University Technical Symposium using Partial Order Planning
// Algorithm: Partial Order Planning (Causal Links + Topological Sort of Dependencies)

#include <iostream>
#include <map>
#include <queue>
#include <set>
#include <string>
#include <utility>
#include <vector>

using namespace std;

struct Operator {
    string name;
    vector<string> pre;
    vector<string> add;
};

int main() {
    cout << "====================================================\n";
    cout << "Problem 13: Symposium Partial Order Planning\n";
    cout << "====================================================\n\n";

    vector<Operator> ops = {
        {"Book_Venue", {"budget_approved"}, {"venue_booked"}},
        {"Confirm_Speakers", {"budget_approved"}, {"speakers_confirmed"}},
        {"Distribute_Invitations", {"venue_booked", "speakers_confirmed"}, {"invitations_sent"}},
        {"Install_Equipment", {"venue_booked"}, {"equipment_installed"}},
        {"Final_Event_Preparation", {"venue_booked", "speakers_confirmed", "invitations_sent", "equipment_installed"}, {"event_ready"}}
    };

    map<string, Operator> steps;
    steps["Start"] = {"Start", {}, {"budget_approved"}};
    steps["Finish"] = {"Finish", {"venue_booked", "speakers_confirmed", "invitations_sent", "equipment_installed", "event_ready"}, {}};

    set<pair<string, string>> orderings;
    orderings.insert({"Start", "Finish"});
    queue<pair<string, string>> openPre;
    for (const string& g : steps["Finish"].pre) openPre.push({"Finish", g});

    cout << "--- CAUSAL LINKS ---\n";
    while (!openPre.empty()) {
        auto [cons, cond] = openPre.front();
        openPre.pop();

        string prod = "";
        for (const auto& kv : steps) {
            if (kv.first == cons) continue;
            for (const string& ad : kv.second.add) if (ad == cond) prod = kv.first;
            if (!prod.empty()) break;
        }
        if (prod.empty()) {
            for (const Operator& op : ops) {
                for (const string& ad : op.add) if (ad == cond) prod = op.name;
                if (!prod.empty()) {
                    steps[prod] = op;
                    orderings.insert({"Start", prod});
                    orderings.insert({prod, "Finish"});
                    for (const string& p : op.pre) openPre.push({prod, p});
                    break;
                }
            }
        }
        orderings.insert({prod, cons});
        cout << "  " << prod << " --[" << cond << "]--> " << cons << "\n";
    }

    map<string, set<string>> adj;
    map<string, int> inDeg;
    for (const auto& kv : steps) inDeg[kv.first] = 0;
    for (const auto& ord : orderings) {
        if (adj[ord.first].insert(ord.second).second) inDeg[ord.second]++;
    }

    priority_queue<string, vector<string>, greater<string>> pq;
    for (const auto& kv : inDeg) if (kv.second == 0) pq.push(kv.first);

    vector<string> plan;
    while (!pq.empty()) {
        string u = pq.top(); pq.pop();
        if (u != "Start" && u != "Finish") plan.push_back(u);
        for (const string& v : adj[u]) {
            if (--inDeg[v] == 0) pq.push(v);
        }
    }

    cout << "\n--- FINAL ACTION SEQUENCE ---\n";
    for (int i = 0; i < static_cast<int>(plan.size()); ++i) {
        cout << "  " << (i + 1) << ". " << plan[i] << "\n";
    }
    return 0;
}
