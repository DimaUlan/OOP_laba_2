#include <iostream>
#include <string>
#include <limits>
#include "Octal.h"

int main() {
    std::string input1, input2, operation;
    
    while (true) {
        std::cout << "one num or 'exit'): ";
        std::cin >> input1;
        if (input1 == "exit") break;
        
        Octal num1;
        try {
            num1 = Octal(input1);
        } catch (const std::invalid_argument&) {
            std::cerr << "error" << std::endl;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        
        std::cout << "operation (+, -, *, ==, !=, <, >, <=, >=): ";
        std::cin >> operation;
        
        if (operation == "==", operation == "!=", operation == "<" || 
            operation == ">", operation == "<=", operation == ">=") {
            std::cout << "one num: ";
            std::cin >> input2;
            
            Octal num2;
            try {
                num2 = Octal(input2);
            } catch (const std::invalid_argument&) {
                std::cerr << "error: " << std::endl;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            bool result_bool = false;
            try {
                if (operation == "==") {
                    result_bool = (num1 == num2);
                } else if (operation == "!=") {
                    result_bool = (num1 != num2);
                } else if (operation == "<") {
                    result_bool = (num1 < num2);
                } else if (operation == ">") {
                    result_bool = (num1 > num2);
                } else if (operation == "<=") {
                    result_bool = (num1 <= num2);
                } else if (operation == ">=") {
                    result_bool = (num1 >= num2);
                }
                std::cout << (result_bool ? "true" : "false") << std::endl;
            } catch (const std::invalid_argument&) {
                std::cerr << "error: " << std::endl;
            }
        }
        else if (operation == "+", operation == "-", operation == "*") {
            std::cout << "two num ";
            std::cin >> input2;
            
            Octal num2;
            try {
                num2 = Octal(input2);
            } catch (const std::invalid_argument&) {
                std::cerr << "error: " << std::endl;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            
            Octal result("0");
            
            try {
                if (operation == "+") {
                    result = num1 + num2;
                } else if (operation == "-") {
                    result = num1 - num2;
                } else if (operation == "*") {
                    result = num1 * num2;
                }
                std::cout << num1.toString() << " " << operation << " " 
                          << num2.toString() << " = " << result.toString() << std::endl;
            } catch (const std::invalid_argument&) {
                std::cerr << "error: " << std::endl;
            }
        } else {
            std::cerr << "error (+, -, *) " << std::endl;
        }
        
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return 0;
}