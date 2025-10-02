#include "../include/Hex.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <cctype>

Hex::Hex() : digits{0} {}

Hex::Hex(const std::string& str) {
    if (str.empty()) {
        digits.push_back(0);
        return;
    }

    for (int i = static_cast<int>(str.length()) - 1; i >= 0; i--) {
        char c = str[i];
        if (c >= '0' && c <= '9') {
            digits.push_back(c - '0');
        } else if (c >= 'A' && c <= 'F') {
            digits.push_back(c - 'A' + 10);
        } else if (c >= 'a' && c <= 'f') {
            digits.push_back(c - 'a' + 10);
        } else {
            throw std::invalid_argument("Invalid hexadecimal digit");
        }
    }
    
    removeLeadingZeros();
}

Hex::Hex(int decimal) {
    if (decimal < 0) throw std::invalid_argument("Negative number not allowed");
    
    if (decimal == 0) {
        digits.push_back(0);
        return;
    }

    int temp = decimal;
    while (temp > 0) {
        digits.push_back(temp % 16);
        temp /= 16;
    }
}

void Hex::removeLeadingZeros() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
}

Hex Hex::add(const Hex& other) const {
    std::vector<unsigned char> result;
    int carry = 0;
    size_t maxSize = std::max(digits.size(), other.digits.size());

    for (size_t i = 0; i < maxSize || carry; i++) {
        int sum = carry;
        if (i < digits.size()) sum += digits[i];
        if (i < other.digits.size()) sum += other.digits[i];
        
        result.push_back(sum % 16);
        carry = sum / 16;
    }

    Hex res;
    res.digits = result;
    return res;
}

Hex Hex::subtract(const Hex& other) const {
    if (less(other)) {
        return Hex("0");
    }

    std::vector<unsigned char> result;
    int borrow = 0;

    for (size_t i = 0; i < digits.size(); i++) {
        int top_digit = digits[i];
        int bottom_digit = (i < other.digits.size()) ? other.digits[i] : 0;
        
        top_digit -= borrow;
        borrow = 0;

        if (top_digit < bottom_digit) {
            top_digit += 16;
            borrow = 1;
        }

        result.push_back(top_digit - bottom_digit);
    }

    while (result.size() > 1 && result.back() == 0) {
        result.pop_back();
    }

    Hex res;
    res.digits = result;
    return res;
}

bool Hex::greater(const Hex& other) const {
    return !equals(other) && !less(other);
}

bool Hex::equals(const Hex& other) const {
    if (digits.size() != other.digits.size()) return false;
    return digits == other.digits;
}

bool Hex::less(const Hex& other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() < other.digits.size();
    }

    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
        if (digits[i] != other.digits[i]) {
            return digits[i] < other.digits[i];
        }
    }
    return false;
}

std::string Hex::toString() const {
    std::string result;
    for (int i = static_cast<int>(digits.size()) - 1; i >= 0; i--) {
        result += (digits[i] < 10) ? ('0' + digits[i]) : ('A' + (digits[i] - 10));
    }
    return result;
}

void Hex::print() const {
    std::cout << toString() << std::endl;
}

int Hex::toDecimal() const {
    int result = 0;
    int power = 1;
    
    for (size_t i = 0; i < digits.size(); i++) {
        result += digits[i] * power;
        power *= 16;
    }
    
    return result;
}