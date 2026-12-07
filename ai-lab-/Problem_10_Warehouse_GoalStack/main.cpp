// Problem 10: Automated Warehouse Robot using Goal Stack Planning
// Algorithm: Recursive Goal Stack Planning using std::stack<std::string>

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

void solveGoalStack(stack<string>& goalStack, set<string>& state,
                    const vector<Action>& actions, vector<string>& plan, int depth = 0) {
    if (goalStack.empty() || depth > 50) return;

    string top = goalStack.top();
    goalStack.pop();

    if (top.rfind("ACT:", 0) == 0) {
        string actName = top.substr(4);
        for (const Action& a : actions) {
            if (a.name == actName) {
                for (const string& p : a.pre) {
                    if (!state.count(p)) {
                        goalStack.push(top);
                        goalStack.push(p);
                        solveGoalStack(goalStack, state, actions, plan, depth + 1);
                        return;
                    }
                }
                for (const string& d : a.del) state.erase(d);
                for (const string& ad : a.add) state.insert(ad);
                plan.push_back(a.name);
                cout << "  Execute Action: " << a.name << "\n";
                break;
            }
        }
    } else if (!state.count(top)) {
        // Choose an action whose add list achieves 'top' (prefer already-ready preconditions)
        int chosen = -1;
        for (int i = 0; i < static_cast<int>(actions.size()); ++i) {
            bool adds = false;
            for (const string& ad : actions[i].add) if (ad == top) adds = true;
            if (!adds) continue;
            if (chosen == -1) chosen = i;
            bool ready = true;
            for (const string& p : actions[i].pre) if (!state.count(p)) ready = false;
            if (ready) { chosen = i; break; }
        }
        if (chosen != -1) {
            const Action& a = actions[chosen];
            goalStack.push("ACT:" + a.name);
            for (int i = static_cast<int>(a.pre.size()) - 1; i >= 0; --i) {
                if (!state.count(a.pre[i])) goalStack.push(a.pre[i]);
            }
        }
    }

    solveGoalStack(goalStack, state, actions, plan, depth + 1);
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 10: Warehouse Robot Goal Stack Planning\n";
    cout << "====================================================\n\n";

    vector<Action> actions = {
        {"Move(Dock, Storage_A)", {"at(Robot, Dock)"}, {"at(Robot, Storage_A)"}, {"at(Robot, Dock)"}},
        {"Move(Loading_Area, Storage_A)", {"at(Robot, Loading_Area)"}, {"at(Robot, Storage_A)"}, {"at(Robot, Loading_Area)"}},
        {"Pick_Up(Package, Storage_A)", {"at(Robot, Storage_A)", "at(Package, Storage_A)", "hand_empty()"},
         {"holding(Package)"}, {"at(Package, Storage_A)", "hand_empty()"}},
        {"Move(Storage_A, Loading_Area)", {"at(Robot, Storage_A)"}, {"at(Robot, Loading_Area)"}, {"at(Robot, Storage_A)"}},
        {"Place_On_Vehicle(Package, Loading_Area)", {"holding(Package)", "at(Robot, Loading_Area)", "at(Vehicle, Loading_Area)"},
         {"on_vehicle(Package)", "hand_empty()"}, {"holding(Package)"}}
    };

    set<string> state = {"at(Robot, Dock)", "at(Package, Storage_A)", "at(Vehicle, Loading_Area)", "hand_empty()"};
    vector<string> goals = {"on_vehicle(Package)", "at(Robot, Loading_Area)"};

    stack<string> goalStack;
    for (int i = static_cast<int>(goals.size()) - 1; i >= 0; --i) goalStack.push(goals[i]);

    vector<string> plan;
    cout << "--- GOAL STACK EXECUTION TRACE ---\n";
    solveGoalStack(goalStack, state, actions, plan);

    cout << "\n--- FINAL ACTION SEQUENCE ---\n";
    for (int i = 0; i < static_cast<int>(plan.size()); ++i) {
        cout << "  " << (i + 1) << ". " << plan[i] << "\n";
    }
    return 0;
}
