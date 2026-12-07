// Problem 12: Hospital Patient Admission using Goal Stack Planning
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
        for (const Action& a : actions) {
            bool adds = false;
            for (const string& ad : a.add) if (ad == top) adds = true;
            if (adds) {
                goalStack.push("ACT:" + a.name);
                for (int i = static_cast<int>(a.pre.size()) - 1; i >= 0; --i) {
                    if (!state.count(a.pre[i])) goalStack.push(a.pre[i]);
                }
                break;
            }
        }
    }

    solveGoalStack(goalStack, state, actions, plan, depth + 1);
}

int main() {
    cout << "====================================================\n";
    cout << "Problem 12: Hospital Patient Admission Planning\n";
    cout << "====================================================\n\n";

    vector<Action> actions = {
        {"Patient_Registration()", {"patient_arrived()", "id_verified()"}, {"registered()"}, {}},
        {"Medical_Examination()", {"registered()", "doctor_available()"}, {"examined()"}, {}},
        {"Bed_Allocation()", {"registered()", "examined()", "bed_available()"}, {"bed_allocated()"}, {"bed_available()"}},
        {"Admission_Confirmation()", {"registered()", "examined()", "bed_allocated()"}, {"admission_confirmed()"}, {}}
    };

    set<string> state = {"patient_arrived()", "id_verified()", "doctor_available()", "bed_available()"};
    vector<string> goals = {"registered()", "examined()", "bed_allocated()", "admission_confirmed()"};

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
