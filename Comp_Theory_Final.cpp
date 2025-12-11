// Comp_Theory_Final.cpp
// Deterministic PDA for the language L = { a^n b^n | n >= 0 }

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

// (State, Read char, Pop) -> (New State, Push)
vector<char> st = {'$'};
enum States { qs, q, qa, qb, qf }; //States : qs (start), q (Only state that actually "reads" input), qa, qb, qf (Final)
States Last_State = qs;
int step_num = 0;

void printStack(const vector<char>& st) {
    for (int i = st.size() - 1; i >= 0; i--) {
        cout << st[i] << " ";
    }
}

void printStatement(States s, string input, string State_Rule, string R_Rule) {
    string state;
    switch (s){
        case qs: state = "qs"; break;
        case  q: state = "q";  break;
        case qa: state = "qa"; break;
        case qb: state = "qb"; break;
        case qf: state = "qf"; break;
    }

    cout << left 
         << setw(4) << step_num << " | " << 
            setw(5) << state << " | " << 
            setw(13) << input<< " | ";
    printStack(st);
    int stackLen = st.size() * 2; // each char + space = 2
    if (stackLen < 18) {
        cout << string(18 - stackLen, ' ');
    }
    cout << " | " << left 
                  << setw(23) << State_Rule << 
            " | " << setw(20) << R_Rule << endl;
}

void dpda(States s, string input) { 
    switch(s){
        case qs: //qs --> q, push S
            printStatement(q, input, "", "");
            st.push_back('S');
            step_num++;
            dpda(q, input);
            Last_State = qs;
        break;

        case q:
            if (Last_State == qs) { // From start state
                printStatement(s, input, "(qs, e, S) -> (q, e)", "Start Rule");
            }
            else if (Last_State == qa){ //qa --> q 
                printStatement(s, input, "(qa, e, a) -> (q, e)", "");
            }
            else if (Last_State == qb){ //qb --> q
                printStatement(s, input, "(qb, e, b) -> (q, e)", "");
            }

            Last_State = q;
            step_num++;

            if(input[0] == 'a') {
                dpda(qa, input.substr(1));
            }
            else if(input[0] == 'b') {
                dpda(qb, input.substr(1));
            }
            else if(input.empty()) {
                dpda(qf, input);
            }
        break;

        case qa:     
            if(Last_State == q){ // q --> qa
                printStatement(s, input, "(q, a, e) -> (qa, e)", "");
                Last_State = qa;
                step_num++;
                dpda(qa, input);
            }
            else if (Last_State == qa){   //qa --> qa, push aSb           
                if(st.back() == 'S') {
                    st.pop_back();
                    st.push_back('b');
                    st.push_back('S');
                    st.push_back('a');
                    printStatement(s, input, "(qa, e, S) -> (qa, aSb)", "S -> aSb");
                    step_num++;
                    dpda(qa, input);
                }
                else if(st.back() == 'a') { //qa --> q, pop a
                    st.pop_back();
                    printStatement(s, input, "(qa, e, a) -> (qa, e)", "");
                    step_num++;
                    dpda(q, input);
                }
            }
        break;

        case qb:
            if(Last_State == q){ // q --> qb
                printStatement(s, input, "(q, b, e) -> (qb, e)", "");
                Last_State = qb;
                step_num++;
                dpda(qb, input);
            }
            else if (Last_State == qb){                
                if(st.back() == 'S') { //qb --> qb, S --> ε
                    st.pop_back();
                    printStatement(s, input, "(qb, e, S) -> (qb, e)", "S -> ε");
                    step_num++;
                    dpda(qb, input);
                }
                else if(st.back() == 'b') { //qb --> q, pop b
                    st.pop_back();
                    printStatement(s, input, "(qb, e, b) -> (qb, e)", "");
                    step_num++;
                    dpda(q, input);
                }
            }
        break;

        case qf:
            // Final state reached
            if(st.back() == '$') {
                printStatement(s, input, "(q, e, $) -> (qf, e)", "Accept Rule");
                cout << "Input accepted." << endl;
            }
            else {
                cout << "Input rejected." << endl;
            }
            step_num = 0; // Reset step number for next input
        break;
    }
}

int main(){
    cout<<endl;
    cout<< "Deterministic PDA for the language L = { a^n b^n | n >= 0 }" << endl;
    cout<< "---------------------------------------------------------" << endl;
    vector<string> test_strings = {"aabb", "aaabbb", "aaaabbbb", "aaaaabbbbb", "aaaaaabbbbbb"};
    for(int i = 0; i < test_strings.size(); i++) {
        cout << "Processing input string: \"" << test_strings[i] << "\"" << endl;
        cout << left 
             << setw(4) << "Step" << " | "
             << setw(5) << "State" << " | "
             << setw(13) << "Input" << " | "
             << setw(18) << "Stack" << " | "
             << setw(23) << "State Transition" << " | "
             << setw(20) << "R Rule" << endl;
        dpda(qs, test_strings[i]);
        cout << "---------------------------------------------------------------------" << endl;
        cout << endl;
    
    }
    return 0;
}

