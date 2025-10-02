#ifndef HEX_H
#define HEX_H

#include <vector>
#include <string>

class Hex {
private:
    std::vector<unsigned char> digits;

    void removeLeadingZeros();

public:
    Hex();
    Hex(const std::string& str);
    Hex(int decimal);

    Hex add(const Hex& other) const;
    Hex subtract(const Hex& other) const;

    bool equals(const Hex& other) const;
    bool less(const Hex& other) const;
    
    bool greater(const Hex& other) const;

    std::string toString() const;
    void print() const;
    int toDecimal() const;
};

#endif