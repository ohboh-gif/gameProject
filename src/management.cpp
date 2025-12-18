#include "management.h"
#include <string>

std::string formatTwoDigits(int num){
    // Optimization: Simple math is efficient enough for this purpose
    int digit = num % 10;
    int tens = (num / 10) % 10; 
    std::string result = std::string(1, '0' + tens) + std::string(1, '0' + digit);
    return result;
}
