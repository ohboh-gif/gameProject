#include "mangement.h"
#include <string>

std::string 2_string(int num){
    int digit = num%10;
    int tens = num/10;
    std::string result = std::string(1, '0' + tens) + std::string(1, '0' + digit);
    return result;
}
    // result == "project 1 project 2 ... project 20"
