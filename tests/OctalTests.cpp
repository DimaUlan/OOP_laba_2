#include "gtest/gtest.h"
#include "Octal.h"

TEST(OctalTest, ConstructorFromString) {
    Octal octal("123");
    EXPECT_EQ(octal.toString(), "123");
}

TEST(OctalAdditionTest, BasicAddition) {
    Octal a("123"), b("456");
    Octal result = a + b;
    EXPECT_EQ(result.toString(), "601");
}

TEST(OctalMultiplicationTest, ExampleMultiplication) {
    Octal a("7"), b("45");
    Octal result = a * b;
    EXPECT_EQ(result.toString(), "403");
}

TEST(OctalSubtractionTest, ExampleSubtraction) {
    Octal a("1000"), b("123");
    Octal result = a - b;
    EXPECT_EQ(result.toString(), "655");
}

TEST(OctalComparisonTest, BasicComparisons) {
    Octal a("123"), b("456");
    EXPECT_TRUE(a < b);
    EXPECT_FALSE(a > b);
    EXPECT_TRUE(a != b);
    EXPECT_TRUE(a <= b);
    EXPECT_FALSE(a >= b);
    EXPECT_FALSE(a == b);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}