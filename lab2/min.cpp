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

struct state {
    string name;
    map<string, string> transitions;
    bool acceptable = 0;
    vector<string> identical;
};

vector<state> states;
unordered_map<string, size_t> stateIndex;

state* findState(const string& name) {
    auto it = stateIndex.find(name);
    return &states[it->second];
}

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

int main(int argc, char* argv[]) {
    vector<string> alphabet;
    string startingState;

    string input;
    vector<string> parts;

    ifstream file(argv[1]);

    //input the state names
    getline(file, input);
    parts = split(input, ',');
    for (auto part : parts) {
        state st;
        st.name = part;
        states.push_back(st);
        stateIndex[part] = states.size() - 1;
    }

    //input the alphabet
    string alphabetFullString;
    getline(file, alphabetFullString);
    parts = split(alphabetFullString, ',');
    for (auto part : parts) {
        alphabet.push_back(part);
    }

    //input the acceptable state
    getline(file, input);
    parts = split(input, ',');
    for (auto part : parts) {
        findState(part)->acceptable = true;
    }

    //input the starting state
    getline(file, startingState);

    //input the state transitions
    while (getline(file, input)) {
        input.erase(remove(input.begin(), input.end(), '-'), input.end());
        parts = split(input, '>');
        string nextState = parts[1];
        parts = split(parts[0], ',');
        //parts[0], parts[1] -> nextState

        findState(parts[0])->transitions[parts[1]] = nextState;
    }

    //remove unreachable
    set<string> reachable;  //currently reachable states
    set<string> reachStep;  //states reachable from currently reachable states
    size_t previousSize;    //to follow if there were changes
    reachable.insert(startingState);
    do {
        previousSize = reachable.size();
        for (string st : reachable) {
            for (auto transition : findState(st)->transitions) {    //add possible next states
                reachStep.insert(transition.second);
            }
        }

        reachable.insert(reachStep.begin(), reachStep.end());   //update currently reachable
        reachStep.clear();  //prepare for next step
    } while (previousSize < reachable.size());
  
    //fixing things up
    vector<state> newStates;
    int index = 0;
    for (string str : reachable) {
        newStates.push_back(*findState(str));
        stateIndex[str] = index++;
    }

    states.clear();
    for (state st : newStates) {
        states.push_back(st);
    }
    newStates.clear();

    //intialize identical states by acceptability
    for (size_t i = 0 ; i < states.size() - 1; i++) {
        state *st = &states[i];
        for (size_t j = i + 1 ; j < states.size() ; j++) {
            if (st->acceptable == states[j].acceptable) st->identical.push_back(states[j].name);
        }
    }

    //the main algorithm (third)
    pair<string, string> nextStates;    //the transition of the current pair with the current symbol
    bool change;
    do {
        change = false;
        for (size_t i = 0 ; i < states.size() - 1 ; i++) {
            state *st1 = &states[i];
            for (size_t j = 0 ; j < st1->identical.size() ; j++) {
                state *st2 = findState(st1->identical[j]);

                for (string symbol : alphabet) {
                    nextStates.first = st1->transitions[symbol];
                    nextStates.second = st2->transitions[symbol];

                    int comp = nextStates.first.compare(nextStates.second);
                    if (comp) { //if the states are different then check if they're identical
                        if (comp > 0) { //swap if necessary
                            string tmp = nextStates.first; 
                            nextStates.first = nextStates.second; 
                            nextStates.second = tmp;
                        }

                        bool identical = 0;
                        for (string idenState : findState(nextStates.first)->identical) {   //check if states transition pair is identical
                            if (idenState.compare(nextStates.second) == 0) {
                                identical = 1;
                                break;
                            }
                        }

                        if (!identical) {   //if the states transition pair is not identical then neither is the pair of states that transitioned
                            st1->identical.erase(st1->identical.begin() + j);
                            change = true;
                            break;
                        }
                    }
                }
            }
        }
    } while (change);

    //remove identical states that aren't lexicographically first
    //findState() FUNCTION IS NOW INVALIDATED!!!
    for (size_t i = 0 ; i < states.size() ; i++) {
        for (size_t j = 0 ; j < states[i].identical.size() ; j++) {
            for (size_t k = i + 1 ; k < states.size() ; k++) {
                if (states[k].name == states[i].identical[j]) {
                    states.erase(states.begin() + k);
                    break;
                }
            }
        }
    }

    //renaming states to the lexicographically first state in it's identical group (key changes to value)
    //this isn't a necessary step, but it speeds up transition changes
    unordered_map<string, string> renames;  
    for (size_t i = 0; i < states.size() ; i++) {
        string renameTo = states[i].name;
        for (size_t j = 0 ; j < states[i].identical.size() ; j++) {
            renames[states[i].identical[j]] = renameTo;
        }
    }
    //reflexive renaming for optimization
    for (state st : states) {
        renames[st.name] = st.name;
    }

    //replacing the transitions
    for (state &st : states) {
        for (auto &trans : st.transitions) {
            trans.second = renames[trans.second];
        }
    }

    //replace starting state
    startingState = renames[startingState];

    //output the state names
    bool first = true;
    for (state st : states) {
        if (!first) cout << ',';
        else first = false;

        cout << st.name;
    }
    cout << '\n';

    //output the alphabet
    cout << alphabetFullString << '\n';

    //output the acceptable states
    first = true;
    for (state st : states) {
        if (st.acceptable) {
            if (!first) cout << ',';
            else first = false;
            cout << st.name;
        }
    }

    //output the starting state
    cout << '\n' << startingState << '\n';

    //output the transitions
    first = true;
    for (state st : states) {
        for (auto trans : st.transitions) {
            if (!first) cout << '\n';
            else first = false;

            cout << st.name << ',' << trans.first << "->" << trans.second;
        }
    }
    cout << '\n';
}