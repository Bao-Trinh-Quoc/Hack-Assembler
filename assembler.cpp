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

};





int main(int argc, char* argv[]) {

    if (argc < 2) {
        cerr << "Wrong \n";
        return 1;
    }


    return 0;
}