#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iostream>

using namespace std;

class Parser {
public:
    enum InstructionType {
        A_INS,
        C_INS
    };
private:

    ifstream f;
    string currentInstruction = "";
public:
    Parser(string filename) {
        f.open(filename);
    }

    bool hasMoreLines() {
        if (f.peek() == std::ifstream::traits_type::eof()) 
            return false;
        
        return true;
    }

    void advance() {
        string line;
        while (getline(f, line)) {
            size_t idx = line.find("//"); 
            if (idx != string::npos) {
                // cut off everything from // to the end
                line.erase(idx);
            }
            // clean out whitespace
            line.erase(remove_if(line.begin(), line.end(),
                     [](unsigned char c) { return isspace(c); }),line.end());
            if (line.empty())
                continue;
            else {
                currentInstruction = line;   
                break;
            }
        }
    }
    // return the type of current instruction
    InstructionType instructionType() {
        if (currentInstruction[0] == '@')
            return A_INS;
        else
            return C_INS;
    }

    string symbol() {
        if (instructionType() == A_INS)
            // get rid of @
            return currentInstruction.substr(1);

        return "";
    }

    string dest() {
        if (instructionType() == C_INS) {
            // if there are no =, return ""
            size_t idx = currentInstruction.find("=");
            if (idx == string::npos)
                return "";
            // otherwise return the part before =
            return currentInstruction.substr(0, idx);
        }
        return "";
    }

    string comp() {
        if (instructionType() == C_INS) {
            int start = 0;
            int end = 0;
            size_t idx = currentInstruction.find("=");
            if (idx == string::npos)
                start = 0;
            else
                start = idx + 1;

            // find the pos before ;
            size_t idx2 = currentInstruction.find(";");
            if (idx2 == string::npos)
                end = currentInstruction.size();
            else
                end = idx2;

            return currentInstruction.substr(start, end - start);
        }

        return "";
    }

    string jump() {
        if (instructionType() == C_INS) {
            size_t idx = currentInstruction.find(";");
            if (idx == string::npos)
                return "";
            // return the part after ;
            return currentInstruction.substr(idx + 1);
        }

        return "";
    }

};





int main(int argc, char* argv[]) {

    if (argc < 2) {
        cerr << "Wrong \n";
        return 1;
    }


    return 0;
}