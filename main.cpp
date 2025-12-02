#include <iostream>
#include <vector>
#include <string>
using namespace std;

//This function is the buggy version from the lab handout.
//Fault:it starts the loop at i=1, which skips attendance_records[0].
bool faillecture_buggy(const vector<int>& attendance_records) {
    int absent_count = 0;//Counts how many lectures the student missed (0s)

    //Fault here:starts at 1, so lecture 1 (index 0) is never checked.
    for (int i = 1; i < (int)attendance_records.size(); ++i) {
        //If value is 0, student was absent, add 1; otherwise add 0.
        absent_count += (attendance_records[i] == 0);
    }

    //Student fails if they missed 3 or more lectures.
    return absent_count >= 3;
}

//This is the correct version.
//Fix:loop starts at i=0 so every lecture is counted.
bool faillecture_fixed(const vector<int>& attendance_records) {
    int absent_count = 0;//Counts total absences across all lectures

    //Correct:start at 0 to include the first lecture.
    for (int i = 0; i < (int)attendance_records.size(); ++i) {
        absent_count += (attendance_records[i] == 0);
    }

    return absent_count >= 3;
}

//This helper counts absences starting from a chosen index.
//We use it to show how the buggy function differs (it effectively starts at 1).
int absences_from(const vector<int>& v, int start_index) {
    int c = 0;//Absence counter
    for (int i = start_index; i < (int)v.size(); ++i) {
        c += (v[i] == 0);
    }
    return c;
}

//This helper checks whether the record follows the lab spec:
//Exactly 10 lectures,and each entry must be 0 or 1.
bool valid_record(const vector<int>& v) {
    if (v.size() != 10) return false;//Must be exactly 10 values
    for (int x : v) {
        if (x != 0 && x != 1) return false;//Only 0 or 1 allowed
    }
    return true;
}

//Converts a vector like {1,0,1} into a nice printable string: "[1, 0, 1]"
string record_to_string(const vector<int>& v) {
    string s = "[";
    for (int i = 0; i < (int)v.size(); ++i) {
        s += to_string(v[i]);
        if (i != (int)v.size() - 1) s += ", ";
    }
    s += "]";
    return s;
}

//Runs a single test case and prints everything needed to explain:
//-Fault execution
//Error state (wrong internal count)
//Failure (wrong final output)
void run_case(const string& name, const vector<int>& record) {
    cout << "=== " << name << " ===\n";
    cout << "Record: " << record_to_string(record) << "\n";

    //If record is invalid,we stop and report it.
    if (!valid_record(record)) {
        cout << "Invalid record: must be 10 values and only 0/1.\n\n";
        return;
    }

    //Correct absent count checks ALL lectures (start_index=0).
    int correct_abs = absences_from(record, 0);

    //Buggy absent count imitates the bug by starting at index 1.
    int buggy_abs = absences_from(record, 1);

    //Expected output according to the spec (use fixed version).
    bool expected = faillecture_fixed(record);

    //Actual output produced by the buggy function.
    bool actual = faillecture_buggy(record);

    //Print counts to show whether we entered an error state.
    cout << "Correct absent count: " << correct_abs << "\n";
    cout << "Buggy absent count:   " << buggy_abs << " (skips index 0)\n";

    //Print expected vs actual to show whether we got a failure.
    cout << "Expected output (fixed): " << (expected ? "true" : "false") << "\n";
    cout << "Actual output (buggy):   " << (actual ? "true" : "false") << "\n";

    //Extra explanation lines that match the lab vocabulary.
    //Error state means internal state differs from correct (here:absent_count differs).
    bool error_state = (correct_abs != buggy_abs);

    //Failure means external behavior differs from expected return value.
    bool failure = (expected != actual);

    cout << "Error state? " << (error_state ? "YES" : "NO") << "\n";
    cout << "Failure?     " << (failure ? "YES" : "NO") << "\n\n";
}

int main() {
    //Q3:Fault executes,but no error state.
    //Make index 0 = 1,so skipping it doesn't change absence count.
    vector<int> tc3 = {1, 1, 1, 0, 1, 0, 1, 1, 1, 1};

    //Q4:Error state but not failure.
    //Make index 0 = 0,but keep total absences far from threshold so output stays false.
    vector<int> tc4 = {0, 1, 1, 1, 0, 1, 1, 1, 1, 1};

    //Q5:Failure.
    //Make total absences exactly 3 INCLUDING index 0 = 0.
    //Correct says fail=true,but buggy drops it to 2 absences so returns false.
    vector<int> tc5 = {0, 1, 1, 0, 1, 1, 1, 0, 1, 1};

    //Run and print each required scenario case.
    run_case("Q3 Test Case (fault executed, no error state)", tc3);
    run_case("Q4 Test Case (error state, no failure)", tc4);
    run_case("Q5 Test Case (failure)", tc5);

    //Q2 note:Under spec (10 entries), you can't make the loop not execute.
    //Only size 0 or 1 would skip the loop, but that violates the lab's 10-lecture record rule.
    return 0;
}
