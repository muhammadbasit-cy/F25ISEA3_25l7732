#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>


bool isPalindrome(const std::string& str) {
    std::string reversed_str = str;
    std::reverse(reversed_str.begin(), reversed_str.end());
    return str == reversed_str;
}

void toUpper(std::string& str) {
    std::transform(str.begin(), str.end(), str.begin(), 
        [](unsigned char c){ return std::toupper(c); });
}

int main() {
    const std::string EXIT_COMMAND = "ESC";
    std::string input_str;

    do {
        std::cout << "\n-----------------------------------------------------" << std::endl;
        std::cout << "Enter a string (or type 'Esc' to quit): " << std::endl;
        if (!std::getline(std::cin >> std::ws, input_str)) {
             break;
        }

        std::string command_check = input_str;
        toUpper(command_check);

        // I am using a text command ("ESC") instead of the Esc button 
        // because console I/O libraries (like std::getline) are unreliable 
        // at capturing single-key control codes across different operating systems and 
        // terminal emulators.
        if (command_check == EXIT_COMMAND) {
            std::cout << "Exiting program. Goodbye!" << std::endl;
            break;
        }


        if (isPalindrome(input_str)) {
            std::cout << "Result: 'Palindrome'" << std::endl;
        } else {
            std::cout << "Result: 'Not Palindrome'" << std::endl;
        }

    } while (true);

    return 0;
}
