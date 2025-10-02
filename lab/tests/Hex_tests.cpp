#include <gtest/gtest.h>
#include "../include/Hex.h"
#include <stdexcept>

// Тесты конструкторов
TEST(HexTest, DefaultConstructor) {
    Hex hex;
    EXPECT_EQ("0", hex.toString());
    EXPECT_EQ(0, hex.toDecimal());
}

TEST(HexTest, StringConstructor) {
    Hex hex1("1A3");
    EXPECT_EQ("1A3", hex1.toString());
    EXPECT_EQ(419, hex1.toDecimal());
    
    Hex hex2("FF");
    EXPECT_EQ("FF", hex2.toString());
    EXPECT_EQ(255, hex2.toDecimal());
    
    Hex hex3("0");
    EXPECT_EQ("0", hex3.toString());
    EXPECT_EQ(0, hex3.toDecimal());
    
    Hex hex4("abc");
    EXPECT_EQ("ABC", hex4.toString());
    EXPECT_EQ(2748, hex4.toDecimal());
}

TEST(HexTest, StringConstructorInvalid) {
    EXPECT_THROW(Hex("G12"), std::invalid_argument);
    EXPECT_THROW(Hex("12Z4"), std::invalid_argument);
    EXPECT_THROW(Hex("12.4"), std::invalid_argument);
}

TEST(HexTest, IntConstructor) {
    Hex hex1(255);
    EXPECT_EQ("FF", hex1.toString());
    EXPECT_EQ(255, hex1.toDecimal());
    
    Hex hex2(0);
    EXPECT_EQ("0", hex2.toString());
    EXPECT_EQ(0, hex2.toDecimal());
    
    Hex hex3(4096);
    EXPECT_EQ("1000", hex3.toString());
    EXPECT_EQ(4096, hex3.toDecimal());
    
    Hex hex4(16);
    EXPECT_EQ("10", hex4.toString());
    EXPECT_EQ(16, hex4.toDecimal());
}

TEST(HexTest, IntConstructorInvalid) {
    EXPECT_THROW(Hex(-1), std::invalid_argument);
    EXPECT_THROW(Hex(-100), std::invalid_argument);
}

TEST(HexTest, CopyConstructor) {
    Hex hex1("1A3");
    Hex hex2(hex1);
    EXPECT_EQ("1A3", hex2.toString());
    EXPECT_EQ(419, hex2.toDecimal());
    EXPECT_TRUE(hex1.equals(hex2));
}

// Тесты операций сложения
TEST(HexTest, AddBasic) {
    Hex hex1("A");
    Hex hex2("5");
    Hex result = hex1.add(hex2);
    EXPECT_EQ("F", result.toString());
    EXPECT_EQ(15, result.toDecimal());
}

TEST(HexTest, AddWithCarry) {
    Hex hex1("FF");
    Hex hex2("1");
    Hex result = hex1.add(hex2);
    EXPECT_EQ("100", result.toString());
    EXPECT_EQ(256, result.toDecimal());
}

TEST(HexTest, AddLargeNumbers) {
    Hex hex1("FFF");
    Hex hex2("1");
    Hex result = hex1.add(hex2);
    EXPECT_EQ("1000", result.toString());
    EXPECT_EQ(4096, result.toDecimal());
}

TEST(HexTest, AddZero) {
    Hex hex1("1A3");
    Hex hex2("0");
    Hex result = hex1.add(hex2);
    EXPECT_EQ("1A3", result.toString());
    EXPECT_TRUE(hex1.equals(result));
}

TEST(HexTest, AddCommutative) {
    Hex hex1("A");
    Hex hex2("B");
    Hex result1 = hex1.add(hex2);
    Hex result2 = hex2.add(hex1);
    EXPECT_TRUE(result1.equals(result2));
    EXPECT_EQ("15", result1.toString());
}

// Тесты операций вычитания
TEST(HexTest, SubtractBasic) {
    Hex hex1("F");
    Hex hex2("A");
    Hex result = hex1.subtract(hex2);
    EXPECT_EQ("5", result.toString());
    EXPECT_EQ(5, result.toDecimal());
}

TEST(HexTest, SubtractWithBorrow) {
    Hex hex1("100");
    Hex hex2("1");
    Hex result = hex1.subtract(hex2);
    EXPECT_EQ("FF", result.toString());
    EXPECT_EQ(255, result.toDecimal());
}

TEST(HexTest, SubtractEqual) {
    Hex hex1("ABC");
    Hex hex2("ABC");
    Hex result = hex1.subtract(hex2);
    EXPECT_EQ("0", result.toString());
    EXPECT_EQ(0, result.toDecimal());
}

TEST(HexTest, SubtractZero) {
    Hex hex1("1A3");
    Hex hex2("0");
    Hex result = hex1.subtract(hex2);
    EXPECT_EQ("1A3", result.toString());
    EXPECT_TRUE(hex1.equals(result));
}

TEST(HexTest, SubtractResultZero) {
    Hex hex1("A");
    Hex hex2("B");
    Hex result = hex1.subtract(hex2);
    EXPECT_EQ("0", result.toString());
    EXPECT_EQ(0, result.toDecimal());
}

// Тесты сравнения
TEST(HexTest, Equals) {
    Hex hex1("1A3");
    Hex hex2("1A3");
    Hex hex3("1A4");
    
    EXPECT_TRUE(hex1.equals(hex2));
    EXPECT_FALSE(hex1.equals(hex3));
    EXPECT_TRUE(hex1.equals(hex1));
}

TEST(HexTest, Less) {
    Hex hex1("A");
    Hex hex2("B");
    Hex hex3("A");
    Hex hex4("100");
    
    EXPECT_TRUE(hex1.less(hex2));
    EXPECT_FALSE(hex2.less(hex1));
    EXPECT_FALSE(hex1.less(hex3));
    EXPECT_TRUE(hex1.less(hex4));
    EXPECT_TRUE(hex2.less(hex4));
}

TEST(HexTest, Greater) {
    Hex hex1("B");
    Hex hex2("A");
    Hex hex3("B");
    Hex hex4("100");
    
    EXPECT_TRUE(hex1.greater(hex2));
    EXPECT_FALSE(hex2.greater(hex1));
    EXPECT_FALSE(hex1.greater(hex3));
    EXPECT_TRUE(hex4.greater(hex1));
    EXPECT_TRUE(hex4.greater(hex2));
}

// Тесты преобразований
TEST(HexTest, ToDecimal) {
    EXPECT_EQ(0, Hex("0").toDecimal());
    EXPECT_EQ(10, Hex("A").toDecimal());
    EXPECT_EQ(15, Hex("F").toDecimal());
    EXPECT_EQ(16, Hex("10").toDecimal());
    EXPECT_EQ(255, Hex("FF").toDecimal());
    EXPECT_EQ(4096, Hex("1000").toDecimal());
    EXPECT_EQ(2748, Hex("ABC").toDecimal());
}

TEST(HexTest, ToString) {
    EXPECT_EQ("0", Hex(0).toString());
    EXPECT_EQ("A", Hex(10).toString());
    EXPECT_EQ("F", Hex(15).toString());
    EXPECT_EQ("10", Hex(16).toString());
    EXPECT_EQ("FF", Hex(255).toString());
    EXPECT_EQ("1000", Hex(4096).toString());
}

// Комплексные тесты
TEST(HexTest, ComplexOperations) {
    Hex hex1("123");
    Hex hex2("ABC");
    Hex hex3("FF");
    
    Hex result = hex1.add(hex2).subtract(hex3);
    EXPECT_EQ("AE0", result.toString());
    EXPECT_EQ(2784, result.toDecimal());
}

TEST(HexTest, ChainOperations) {
    Hex result = Hex("10").add(Hex("20")).subtract(Hex("5"));
    EXPECT_EQ("2B", result.toString());
    EXPECT_EQ(43, result.toDecimal());
}

TEST(HexTest, LargeNumberOperations) {
    Hex hex1("FFFFFF");
    Hex hex2("1");
    Hex result = hex1.add(hex2);
    EXPECT_EQ("1000000", result.toString());
    EXPECT_EQ(16777216, result.toDecimal());
}

// Тесты граничных случаев
TEST(HexTest, EdgeCases) {
    Hex hex1("7FFFFFFF");
    EXPECT_EQ(2147483647, hex1.toDecimal());
    
    Hex hex2("1000000");
    EXPECT_EQ(16777216, hex2.toDecimal());
}

TEST(HexTest, LeadingZeros) {
    Hex hex1("000ABC");
    EXPECT_EQ("ABC", hex1.toString());
    EXPECT_EQ(2748, hex1.toDecimal());
    
    Hex hex2("000000");
    EXPECT_EQ("0", hex2.toString());
    EXPECT_EQ(0, hex2.toDecimal());
}

// Тесты на согласованность операций
TEST(HexTest, Consistency) {
    Hex a("123");
    Hex b("67");
    Hex c("45");
    
    Hex result1 = a.add(b).subtract(c);
    Hex result2 = a.add(b.subtract(c));
    EXPECT_TRUE(result1.equals(result2));
    
    Hex d("50");
    Hex e("50");
    Hex result3 = a.add(d).subtract(e);
    Hex result4 = a.add(d.subtract(e));
    EXPECT_TRUE(result3.equals(result4));
}
// Здесь не можем проверять при b < c, т.к. при таких значениях b.subtract(c) => 0
// И значения равны только в единственном варианте: (a + b) - c == a, что, очевидно,
// выполняется не всегда