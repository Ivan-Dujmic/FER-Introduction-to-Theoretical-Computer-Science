#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <algorithm>
#include <set>
#include <fstream>

using namespace std;

string input;
long unsigned int index;

void S();
void A();
void B();
void C();

void S() {
    cout << 'S';

    if (index < input.size())
        switch (input[index]) {
            case 'a':
                index++;
                A();
                B();
                break;

            case 'b':
                index++;
                B();
                A();
                break;

            default:
                cout << "\nNE";
                exit(0);
                break;
        }
    else {
        cout << "\nNE";
        exit(0);
    }
}

void A() {
    cout << 'A';

    if (index < input.size())
        switch(input[index]) {
            case 'a':
                index++;
                break;
            case 'b':
                index++;
                C();
                break;
            default:
                cout << "\nNE";
                exit(0);
                break;
        }
    else {
        cout << "\nNE";
        exit(0);
    }
}

void B() {
    cout << 'B';

    if (index < input.size()) {
        if (input[index] == 'c') {
            index++;
            if (input[index] == 'c') {
                index++;
                S();
                if (input[index] == 'b') {
                    index++;
                    if (input[index] == 'c') {
                        index++;
                    }
                    else {
                        cout << "\nNE";
                        exit(0);
                    }
                }
                else {
                    cout << "\nNE";
                    exit(0);
                }
            }
            else {
                cout << "\nNE";
                exit(0);
            }
        }
    }
}

void C() {
    cout << 'C';

    A();
    A();
}

int main(int argc, char* argv[]) {
    ifstream file(argv[1]);
    getline(file, input);
    index = 0;
    S();
    if (index >= input.size()) cout << "\nDA";
    else cout << "\nNE";

    return 0;
}