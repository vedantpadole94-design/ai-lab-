// Practical No: 12
// Practical Title: Technical Symposium Planning using Partial Order Planning
// Algorithm Used: Partial Order Planning (POP)
// Objective: Identify dependencies, apply causal links and ordering constraints, and produce a valid execution plan.

#include <algorithm>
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
    vector<string> del;
};

struct CausalLink {
    string producer;
    string condition;
    string consumer;
};

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 12\n";
    cout << "SYMPOSIUM PARTIAL ORDER PLANNING\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Partial Order Planning (POP)\n\n";

    vector<Operator> library = {
        {"Book_Venue", {"budget_approved"}, {"venue_booked"}, {}},
        {"Confirm_Speakers", {"budget_approved"}, {"speakers_confirmed"}, {}},
        {"Distribute_Invitations", {"venue_booked", "speakers_confirmed"}, {"invitations_sent"}, {}},
        {"Install_Equipment", {"venue_booked"}, {"equipment_installed"}, {}},
        {"Final_Event_Preparation", {"venue_booked", "speakers_confirmed", "invitations_sent", "equipment_installed"},
         {"event_ready"}, {}}
    };

    map<string, Operator> steps;
    steps["Start"] = {"Start", {}, {"budget_approved"}, {}};
    steps["Finish"] = {"Finish", {"venue_booked", "speakers_confirmed", "invitations_sent", "equipment_installed", "event_ready"}, {}, {}};

    set<pair<string, string>> orderings;
    orderings.insert({"Start", "Finish"});

    vector<CausalLink> causalLinks;
    queue<pair<string, string>> openPreconds;
    for (const string& g : steps["Finish"].pre) {
        openPreconds.push({"Finish", g});
    }

    while (!openPreconds.empty()) {
        auto current = openPreconds.front();
        openPreconds.pop();
        string consumer = current.first;
        string cond = current.second;

        string producer = "";
        for (const auto& kv : steps) {
            if (kv.first == consumer) continue;
            for (const string& eff : kv.second.add) {
                if (eff == cond) {
                    producer = kv.first;
                    break;
                }
            }
            if (!producer.empty()) break;
        }

        if (producer.empty()) {
            for (const Operator& op : library) {
                bool achieves = false;
                for (const string& eff : op.add) if (eff == cond) achieves = true;
                if (achieves) {
                    producer = op.name;
                    steps[producer] = op;
                    orderings.insert({"Start", producer});
                    orderings.insert({producer, "Finish"});
                    for (const string& p : op.pre) {
                        openPreconds.push({producer, p});
                    }
                    break;
                }
            }
        }

        if (producer.empty()) {
            cout << "Error: Cannot satisfy '" << cond << "'.\n";
            return 1;
        }

        causalLinks.push_back({producer, cond, consumer});
        orderings.insert({producer, consumer});

        // Resolve threats if any step deletes 'cond'
        for (const auto& kv : steps) {
            if (kv.first != producer && kv.first != consumer) {
                for (const string& d : kv.second.del) {
                    if (d == cond) {
                        orderings.insert({consumer, kv.first});
                    }
                }
            }
        }
    }

    cout << "--- CAUSAL LINKS (Producer --[Condition]--> Consumer) ---\n";
    for (const auto& link : causalLinks) {
        cout << "  " << link.producer << " --[" << link.condition << "]--> " << link.consumer << "\n";
    }

    cout << "\n--- ORDERING CONSTRAINTS (A < B) ---\n";
    for (const auto& ord : orderings) {
        if (ord.first != "Start" && ord.second != "Finish") {
            cout << "  " << ord.first << " < " << ord.second << "\n";
        }
    }

    // Topological sort to produce a valid linearized execution plan
    map<string, set<string>> adj;
    map<string, int> inDeg;
    for (const auto& kv : steps) inDeg[kv.first] = 0;
    for (const auto& ord : orderings) {
        if (adj[ord.first].insert(ord.second).second) {
            inDeg[ord.second]++;
        }
    }

    priority_queue<string, vector<string>, greater<string>> ready;
    for (const auto& kv : inDeg) {
        if (kv.second == 0) ready.push(kv.first);
    }

    vector<string> linearPlan;
    while (!ready.empty()) {
        string u = ready.top();
        ready.pop();
        linearPlan.push_back(u);
        for (const string& v : adj[u]) {
            inDeg[v]--;
            if (inDeg[v] == 0) ready.push(v);
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "VALID EXECUTION PLAN\n";
    cout << "----------------------------------------\n";
    int num = 1;
    for (const string& act : linearPlan) {
        if (act != "Start" && act != "Finish") {
            cout << "  " << num++ << ". " << act << "\n";
        }
    }
    cout << "\nNote: Book_Venue and Confirm_Speakers have no ordering between them (can run in parallel).\n";
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
