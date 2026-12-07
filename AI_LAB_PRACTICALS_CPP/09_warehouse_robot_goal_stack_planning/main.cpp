// Practical No: 09
// Practical Title: Warehouse Robot Planning using Goal Stack Planning
// Algorithm Used: Goal Stack Planning (STRIPS-style)
// Objective: Plan actions to collect a package from Storage Area A, move to Loading Area, and place it on a delivery vehicle.

#include <iostream>
#include <set>
#include <stack>
#include <string>
#include <vector>

using namespace std;

struct Action {
    string name;
    vector<string> pre;
    vector<string> add;
    vector<string> del;
};

struct StackItem {
    string type; // "PREDICATE", "COMPOUND", or "ACTION"
    string pred;
    vector<string> compound;
    Action action;
};

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 09\n";
    cout << "WAREHOUSE ROBOT GOAL STACK PLANNING\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Goal Stack Planning (STRIPS)\n\n";

    vector<Action> actions = {
        {"Move(Dock, Storage_A)", {"at(Robot, Dock)"}, {"at(Robot, Storage_A)"}, {"at(Robot, Dock)"}},
        {"Move(Loading_Area, Storage_A)", {"at(Robot, Loading_Area)"}, {"at(Robot, Storage_A)"}, {"at(Robot, Loading_Area)"}},
        {"Pick_Up(Package, Storage_A)", {"at(Robot, Storage_A)", "at(Package, Storage_A)", "hand_empty()"},
         {"holding(Package)"}, {"at(Package, Storage_A)", "hand_empty()"}},
        {"Move(Storage_A, Loading_Area)", {"at(Robot, Storage_A)"}, {"at(Robot, Loading_Area)"}, {"at(Robot, Storage_A)"}},
        {"Place_On_Vehicle(Package, Loading_Area)", {"holding(Package)", "at(Robot, Loading_Area)", "at(Vehicle, Loading_Area)"},
         {"on_vehicle(Package)", "hand_empty()"}, {"holding(Package)"}}
    };

    set<string> state = {
        "at(Robot, Dock)",
        "at(Package, Storage_A)",
        "at(Vehicle, Loading_Area)",
        "hand_empty()"
    };

    vector<string> goals = {
        "on_vehicle(Package)",
        "at(Robot, Loading_Area)"
    };

    stack<StackItem> goalStack;
    goalStack.push({"COMPOUND", "", goals, {}});
    for (int i = static_cast<int>(goals.size()) - 1; i >= 0; --i) {
        goalStack.push({"PREDICATE", goals[i], {}, {}});
    }

    vector<string> plan;
    int step = 0;

    cout << "--- GOAL STACK TRACE ---\n";
    while (!goalStack.empty() && step < 50) {
        step++;
        StackItem top = goalStack.top();
        goalStack.pop();

        if (top.type == "PREDICATE") {
            if (state.count(top.pred)) {
                cout << "Step " << step << ": '" << top.pred << "' already satisfied.\n";
                continue;
            }
            int chosenIdx = -1;
            for (int i = 0; i < static_cast<int>(actions.size()); ++i) {
                bool adds = false;
                for (const string& eff : actions[i].add) if (eff == top.pred) adds = true;
                if (!adds) continue;
                if (chosenIdx == -1) chosenIdx = i;
                bool allPreTrue = true;
                for (const string& p : actions[i].pre) if (!state.count(p)) allPreTrue = false;
                if (allPreTrue) { chosenIdx = i; break; }
            }
            if (chosenIdx != -1) {
                const Action& act = actions[chosenIdx];
                cout << "Step " << step << ": Need '" << top.pred << "' -> Push " << act.name << "\n";
                goalStack.push({"ACTION", "", {}, act});
                goalStack.push({"COMPOUND", "", act.pre, {}});
                for (int i = static_cast<int>(act.pre.size()) - 1; i >= 0; --i) {
                    goalStack.push({"PREDICATE", act.pre[i], {}, {}});
                }
            } else {
                cout << "Error: No action achieves '" << top.pred << "'.\n";
                return 1;
            }
        } else if (top.type == "COMPOUND") {
            vector<string> missing;
            for (const string& p : top.compound) {
                if (!state.count(p)) missing.push_back(p);
            }
            if (!missing.empty()) {
                goalStack.push({"COMPOUND", "", top.compound, {}});
                for (int i = static_cast<int>(missing.size()) - 1; i >= 0; --i) {
                    goalStack.push({"PREDICATE", missing[i], {}, {}});
                }
            }
        } else if (top.type == "ACTION") {
            bool ready = true;
            for (const string& p : top.action.pre) {
                if (!state.count(p)) {
                    ready = false;
                    break;
                }
            }
            if (ready) {
                for (const string& d : top.action.del) state.erase(d);
                for (const string& a : top.action.add) state.insert(a);
                plan.push_back(top.action.name);
                cout << "Step " << step << ": EXECUTE " << top.action.name << "\n";
            } else {
                goalStack.push({"ACTION", "", {}, top.action});
                goalStack.push({"COMPOUND", "", top.action.pre, {}});
                for (int i = static_cast<int>(top.action.pre.size()) - 1; i >= 0; --i) {
                    if (!state.count(top.action.pre[i])) {
                        goalStack.push({"PREDICATE", top.action.pre[i], {}, {}});
                    }
                }
            }
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "FINAL ACTION SEQUENCE\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < static_cast<int>(plan.size()); ++i) {
        cout << "  " << (i + 1) << ". " << plan[i] << "\n";
    }

    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
