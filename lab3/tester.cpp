#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <sstream>
#include <chrono>

using namespace std;

void runProgram(const string& inputFile, const string& outputFile) {
    string command = "dpa.exe " + inputFile + " > " + outputFile;      //CHANGE EXE FILE
    system(command.c_str());
}

void testProgram() {
    for (int i = 1 ; i <= 25 ; i++) {   //CHANGE CASE COUNT
        string inputFile;
        string outputFile;
        string checkFile;
        if (i<10) {
            //CHANGE ALL PATHS
            inputFile = "tests\\test0" + to_string(i) + "\\primjer.in";
            outputFile = "tests\\test0" + to_string(i) + "\\myOut.txt";
            checkFile = "tests\\test0" + to_string(i) + "\\primjer.out";
        }
        else {
            //CHANGE ALL PATHS
            inputFile = "tests\\test" + to_string(i) + "\\primjer.in";
            outputFile = "tests\\test" + to_string(i) + "\\myOut.txt";
            checkFile = "tests\\test" + to_string(i) + "\\primjer.out";
        } 

        auto start = chrono::high_resolution_clock::now();
        runProgram(inputFile, outputFile);
        auto end = chrono::high_resolution_clock::now();
        auto duration = chrono::duration_cast<chrono::seconds>(end-start);
        string command = "fc " + checkFile + " " + outputFile + " > nul";
        cout << "Test" << i << " " << system(command.c_str()) << ": " << duration.count() << "s\n";
    }
}

//WILL RETURN 0 IF THE FILES ARE THE SAME AND WILL RETURN 1 IF THERE IS A DIFFERENCE

int main() {
    testProgram();
    return 0;
}