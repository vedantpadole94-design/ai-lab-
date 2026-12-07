// Practical No: 11
// Practical Title: Hospital Patient Admission using Goal Stack Planning
// Algorithm Used: Goal Stack Planning (STRIPS)
// Objective: Generate a valid patient admission sequence: registration, medical exam, bed allocation, and confirmation.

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
    string type;
    string pred;
    vector<string> compound;
    Action action;
};

int main() {
    cout << "========================================\n";
    cout << "PRACTICAL 11\n";
    cout << "HOSPITAL PATIENT ADMISSION PLANNING\n";
    cout << "========================================\n\n";
    cout << "Algorithm: Goal Stack Planning\n\n";

    vector<Action> actions = {
        {"Patient_Registration()", {"patient_arrived()", "id_verified()"}, {"registered()"}, {}},
        {"Medical_Examination()", {"registered()", "doctor_available()"}, {"examined()"}, {}},
        {"Bed_Allocation()", {"registered()", "examined()", "bed_available()"}, {"bed_allocated()"}, {"bed_available()"}},
        {"Admission_Confirmation()", {"registered()", "examined()", "bed_allocated()"}, {"admission_confirmed()"}, {}}
    };

    set<string> state = {"patient_arrived()", "id_verified()", "doctor_available()", "bed_available()"};
    vector<string> goals = {"registered()", "examined()", "bed_allocated()", "admission_confirmed()"};

    stack<StackItem> st;
    st.push({"COMPOUND", "", goals, {}});
    for (int i = static_cast<int>(goals.size()) - 1; i >= 0; --i) {
        st.push({"PREDICATE", goals[i], {}, {}});
    }

    vector<string> plan;
    int step = 0;

    cout << "--- GOAL STACK TRACE ---\n";
    while (!st.empty() && step < 50) {
        step++;
        StackItem top = st.top();
        st.pop();

        if (top.type == "PREDICATE") {
            if (state.count(top.pred)) {
                cout << "Step " << step << ": '" << top.pred << "' satisfied.\n";
                continue;
            }
            for (const Action& a : actions) {
                bool adds = false;
                for (const string& eff : a.add) if (eff == top.pred) adds = true;
                if (adds) {
                    cout << "Step " << step << ": Need '" << top.pred << "' -> Push " << a.name << "\n";
                    st.push({"ACTION", "", {}, a});
                    st.push({"COMPOUND", "", a.pre, {}});
                    for (int i = static_cast<int>(a.pre.size()) - 1; i >= 0; --i) {
                        st.push({"PREDICATE", a.pre[i], {}, {}});
                    }
                    break;
                }
            }
        } else if (top.type == "COMPOUND") {
            vector<string> missing;
            for (const string& p : top.compound) if (!state.count(p)) missing.push_back(p);
            if (!missing.empty()) {
                st.push({"COMPOUND", "", top.compound, {}});
                for (int i = static_cast<int>(missing.size()) - 1; i >= 0; --i) {
                    st.push({"PREDICATE", missing[i], {}, {}});
                }
            }
        } else if (top.type == "ACTION") {
            bool ok = true;
            for (const string& p : top.action.pre) if (!state.count(p)) ok = false;
            if (ok) {
                for (const string& d : top.action.del) state.erase(d);
                for (const string& a : top.action.add) state.insert(a);
                plan.push_back(top.action.name);
                cout << "Step " << step << ": EXECUTE " << top.action.name << "\n";
            } else {
                st.push({"ACTION", "", {}, top.action});
                st.push({"COMPOUND", "", top.action.pre, {}});
                for (int i = static_cast<int>(top.action.pre.size()) - 1; i >= 0; --i) {
                    if (!state.count(top.action.pre[i])) st.push({"PREDICATE", top.action.pre[i], {}, {}});
                }
            }
        }
    }

    cout << "\n----------------------------------------\n";
    cout << "VALID PATIENT ADMISSION SEQUENCE\n";
    cout << "----------------------------------------\n";
    for (int i = 0; i < static_cast<int>(plan.size()); ++i) {
        cout << "  " << (i + 1) << ". " << plan[i] << "\n";
    }
    cout << "\nProgram Executed Successfully!\n";
    return 0;
}
