#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <set>
#include <fstream>
#include <stack>

using namespace std;

//splits string by separator into vector of strings
vector<string> splitToStrings(const string& str, char separator) {
    vector<string> sequence;
    string symbol;
    istringstream symbolStream(str);
    while (getline(symbolStream, symbol, separator)) {
        sequence.push_back(symbol);
    }
    return sequence;
}

//split string by separator into vector of chars
vector<char> splitToChars(const string& str, char separator) {
    vector<char> sequence;
    string symbol;
    istringstream symbolStream(str);
    while (getline(symbolStream, symbol, separator)) {
        char c = symbol[0];
        sequence.push_back(c);
    }
    return sequence;
}

//split string to char vector
vector<char> stringToCharVector(const string& str) {
    vector<char> sequence;
    if (str != "$") for (int i = 0 ; i < str.length() ; i++) {
        sequence.push_back(str[i]);
    }

    return sequence;
}

vector<vector<char>> inputs;
map<string, map<pair<char, char>, pair<string, vector<char>>>> states;
/*
states -> map<stateName, transitions>
transitions -> map<input, output>
input -> pair<alphabetSymbol, stackAlphabetSymbol>
output -> pair<newStateName, listOfAddedStackSymbols>
*/
string startingState;
char startingStack;
vector<string> acceptableStates;
string currentState;
vector<char> DPAstack; //we're using a vector instead of stack so we can print out the entire stack without the need to copy it

//returns top of stack and pops it
char pop() {
    char data = DPAstack[DPAstack.size()-1];
    DPAstack.erase(DPAstack.end()-1);
    return data;
}

char top() {
    return DPAstack[DPAstack.size()-1];
}

void push(char data) {
    DPAstack.push_back(data);
}

void printConfig() {
    cout << currentState << '#';
     if (DPAstack.size()) for (int i = DPAstack.size() - 1 ; i >= 0 ; i--) {
        cout << DPAstack[i];
    } else {cout << "$";}
    cout << '|';
}

//will return 0 if there is no transition for the symbol
//if lastSymbolEpsilonMode is on then 0 means not acceptable
bool doTransition(char symbol, bool lastSymbolEpsilonMode = false) {
    bool didOne = false;
    while (states[currentState].find(make_pair(symbol, top())) != states[currentState].end()) {    //if there is a transition for this state, symbol and stack top...
        didOne = true;
        pair<string, vector<char>> next = states[currentState][make_pair(symbol, pop())];   //get the next state and stack addition
        currentState = next.first;
        for (int i = next.second.size() - 1 ; i >= 0 ; i--) {   //push to stack
            push(next.second[i]);
        }
        printConfig();
        if (lastSymbolEpsilonMode) {
            for (string state : acceptableStates) {
                if (currentState == state) {
                    return true;
                }
            }
        }
        if (symbol != '$') break;   //while loop will loop only for epsilon
    }

    if (!didOne && symbol != '$') return false;
    else if (!lastSymbolEpsilonMode) return true;
    else return false;
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    string input;   //for reading input lines
    vector<string> parts;

    //inputs
    getline(file, input);
    parts = splitToStrings(input, '|');
    for (auto s : parts) {
        inputs.push_back(splitToChars(s, ','));
    }

    //states (names)
    getline(file, input);
    parts = splitToStrings(input, ',');
    for (auto s : parts) {
        states[s];
    }

    //alphabet (don't care)
    getline(file, input);

    //stack alphabet (don't care)
    getline(file, input);

    //acceptableStates
    getline(file, input);
    acceptableStates = splitToStrings(input, ',');

    //starting state
    getline(file, startingState);

    //starting stack
    getline(file, input);
    startingStack = input[0];

    //states (transitions)
    while (getline(file, input)) {
        input.erase(remove(input.begin(), input.end(), '-'), input.end());
        replace(input.begin(), input.end(), '>', ',');
        parts = splitToStrings(input, ',');
        states[parts[0]][make_pair(parts[1][0], parts[2][0])] = make_pair(parts[3], stringToCharVector(parts[4]));
    }

    //simulation
    for (auto inputTape : inputs) {
        currentState = startingState;
        DPAstack.clear();
        push(startingStack);
        printConfig();
        bool reachEnd = true;
        for (int i = 0 ; i < inputTape.size() ; i++) {
            char symbol = inputTape[i];
            
            doTransition('$');

            if (!doTransition(symbol)) {
                cout << "fail|0\n";
                reachEnd = false;
                break;
            }

            if (i == inputTape.size() - 1) {
                for (string state : acceptableStates) {
                    if (currentState == state) {
                        cout << "1\n";
                        reachEnd = false;
                    }
                }
                if (!reachEnd) break;
            }

            if (i < inputTape.size() - 1 ) {
                doTransition('$');
            }
            else if (doTransition('$', true)) {
                cout << "1\n";
                reachEnd = false;
            }
        }

        if (reachEnd) {
            bool accept = false;
            for (string state : acceptableStates) {
                if (currentState == state) {
                    cout << "1\n";
                    accept = true;
                }
            }
            if (!accept) cout << "0\n";
        }
    }
}