#include <iostream>
#include <string>

int main() {
    std::string s = "D=D+1;JLE";
    size_t idx = s.find(";");
    std::string result = s.substr(idx + 1); // "ello"
    std::cout << result << '\n';
}