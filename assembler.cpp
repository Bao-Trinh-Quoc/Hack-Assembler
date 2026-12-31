#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <iostream>
#include <unordered_map>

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

class Code {
private:
    unordered_map<string, string> compMap;
    unordered_map<string, string> destMap;
    unordered_map<string, string> jumpMap; 
public:
    Code() {
        compMap = {
            // a = 0
            {"0",   "0101010"},
            {"1",   "0111111"},
            {"-1",  "0111010"},
            {"D",   "0001100"},
            {"A",   "0110000"},
            {"!D",  "0001101"},
            {"!A",  "0110001"},
            {"-D",  "0001111"},
            {"-A",  "0110011"},
            {"D+1", "0011111"},
            {"A+1", "0110111"},
            {"D-1", "0001110"},
            {"A-1", "0110010"},
            {"D+A", "0000010"},
            {"D-A", "0010011"},
            {"A-D", "0000111"},
            {"D&A", "0000000"},
            {"D|A", "0010101"},
            // a = 1
            {"M",   "1110000"},
            {"!M",  "1110001"},
            {"-M",  "1110011"},
            {"M+1", "1110111"},
            {"M-1", "1110010"},
            {"D+M", "1000010"},
            {"D-M", "1010011"},
            {"M-D", "1000111"},
            {"D&M", "1000000"},
            {"D|M", "1010101"}
            };

        destMap = {
            {"",    "000"},
            {"M",   "001"},
            {"D",   "010"},
            {"DM",  "011"},
            {"MD",  "011"},
            {"A",   "100"},
            {"AM",  "101"},
            {"AD",  "110"},
            {"ADM", "111"},
            {"AMD", "111"}
        };

        jumpMap = {
            {"",    "000"},
            {"JGT", "001"},
            {"JEQ", "010"},
            {"JGE", "011"},
            {"JLT", "100"},
            {"JNE", "101"},
            {"JLE", "110"},
            {"JMP", "111"}
        };
    }

    string dest(string destField) {
        return destMap.at(destField);
    }
    string comp(string compField) {
        return compMap.at(compField);
    }
    string jump(string jumpField) {
        return jumpMap.at(jumpField);
    }
};




int main(int argc, char* argv[]) {

    if (argc < 2) {
        cerr << "Wrong \n";
        return 1;
    }


    return 0;
}