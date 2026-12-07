// Problem 11: Smart Home Assistant using Goal Stack Planning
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
    if (goalStack.empty() || depth > 60) return;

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
    cout << "Problem 11: Smart Home Goal Stack Planning\n";
    cout << "====================================================\n\n";

    vector<Action> actions = {
        {"Enable_Main_Power()", {"power_standby()"}, {"power_on()"}, {"power_standby()"}},
        {"Switch_On_Lights()", {"power_on()", "lights_off()"}, {"lights_on()"}, {"lights_off()"}},
        {"Switch_On_AC()", {"power_on()", "ac_off()"}, {"ac_on()"}, {"ac_off()"}},
        {"Disarm_Door_Alarm()", {"alarm_armed()"}, {"alarm_disarmed()"}, {"alarm_armed()"}},
        {"Unlock_Main_Door()", {"alarm_disarmed()", "door_locked()"}, {"door_unlocked()"}, {"door_locked()"}},
        {"Open_Curtains()", {"power_on()", "curtains_closed()"}, {"curtains_open()"}, {"curtains_closed()"}}
    };

    set<string> state = {
        "power_standby()", "lights_off()", "ac_off()",
        "alarm_armed()", "door_locked()", "curtains_closed()"
    };
    vector<string> goals = {"lights_on()", "ac_on()", "door_unlocked()", "curtains_open()"};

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
