#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <set>
#include <fstream>
#include <unordered_map>

using namespace std;

//splits string by separator into vector
vector<string> split(const string& str, char separator) {
    vector<string> sequence;
    string symbol;
    istringstream symbolStream(str);
    while (getline(symbolStream, symbol, separator)) {
        sequence.push_back(symbol);
    }
    return sequence;
}

void printStates(const set<string>& states) {
    if (states.empty()) cout << "#";
    else {
        bool first = true;
        for (auto state : states) {
            if (first) {
                cout << state;
                first = false;
            }
            else cout << "," << state;
        }
    }
}

struct state {
    string name;
    map<string, vector<string>> transitions;
    set<string> epsilonClosure;
};

vector<state> states;
unordered_map<string, size_t> stateIndex;

state* findState(const string& name) {
    auto it = stateIndex.find(name);
    return &states[it->second];
}

int main(int argc, char* argv[]) {
    vector<vector<string>> inputs;
    vector<string> alphabet;
    vector<string> acceptableStates;
    string startingState;

    ifstream file(argv[1]);
    string input;   //for reading input lines
    vector<string> parts;

    //inputs
    file >> input;
    parts = split(input, '|');
    for (auto s : parts) {
        inputs.push_back(split(s, ','));
    }

    //states (names)
    file >> input;
    parts = split(input, ',');
    for (auto s : parts) {
        state st;
        st.name = s;
        states.push_back(st);
        stateIndex[s] = states.size() - 1;
    }

    //alphabet
    file >> input;
    alphabet = split(input, ',');

    //acceptableStates
    file >> input;
    acceptableStates = split(input, ',');

    //starting state
    file >> startingState;

    //states (transitions)
    
    while (file >> input) {
        input.erase(remove(input.begin(), input.end(), '-'), input.end());
        parts = split(input, '>');
        vector<string> parts2 = split(parts[1], ',');
        parts = split(parts[0], ',');

        if (parts2.size()) {
            if (!(parts2[0] == "#")) {
                findState(parts[0])->transitions[parts[1]] = parts2;
            }
        }
    }

    //epsilon closures
    for (auto& state1 : states) {
        state1.epsilonClosure.insert(state1.name);    //add itself
        bool added = false;     //to check if new ones were added (while loop)
        for (auto eps : state1.transitions["$"]) {   //add transitions for $
            state1.epsilonClosure.insert(eps);
        }
        added = true;
        while (added) {
            added = false;
            for (auto eps : state1.epsilonClosure) {     //go through current closure
                state* state2 = findState(eps);
                if (!state2->epsilonClosure.empty()) {   //if it has a closure...
                    for (auto s : state2->epsilonClosure) {  //add it
                        auto p = state1.epsilonClosure.insert(s);
                        if (p.second) added = true;
                    }
                }
                else if (state2->transitions.count("$")) {   //if it has an $ transition...
                    for (auto s : state2->transitions["$"]) {    //add it
                        if (s == "#") break;    //if it's marked empty then skip
                        auto p = state1.epsilonClosure.insert(s);
                        if (p.second) added = true;
                    }
                }
            }
        }
    }

    //simulator
    for (auto sequence : inputs) {
        set<string> currentStates;
        currentStates.insert(startingState);
        state* st = findState(startingState);
        for (auto s : st->epsilonClosure) currentStates.insert(s);

        printStates(currentStates);

        for (auto symbol : sequence) {    //go through input symbols of the current sequence
            set<string> nextStates;
            for (auto stateName : currentStates) {  //go through current states
                state* state1 = findState(stateName);
                if (state1->transitions.count(symbol)) {      //if it has that transition
                    if (!(state1->transitions[symbol][0] == "#")) {        //if it's not an empty transition
                        for (auto s : state1->transitions[symbol]) {
                            nextStates.insert(s);
                        }
                    }
                }
            }
            set<string> epsilons;
            for (auto stateName : nextStates) {     //go through next states
                state* state1 = findState(stateName);
                for (auto eps : state1->epsilonClosure) {     //find all the epsilons
                    epsilons.insert(eps);
                }
            }
            for (auto eps : epsilons) {     //add all the epsilons
                nextStates.insert(eps);
            }
            currentStates = nextStates;
            cout << "|";
            printStates(currentStates);
        }
        cout << '\n';
    }

    return 0;
}