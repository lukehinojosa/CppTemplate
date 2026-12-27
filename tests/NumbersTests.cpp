#include <doctest/doctest.h>

#include <core/Numbers.h>

TEST_CASE("Whole numbers are read only when the text is nothing else and they fit")
{
    CHECK(core::readWhole("42") == 42);
    CHECK(core::readWhole("-7") == -7);
    CHECK(core::readWhole("2147483647") == 2147483647);
    CHECK_FALSE(core::readWhole("2147483648").has_value());
    CHECK_FALSE(core::readWhole("99999999999999999999").has_value());
    CHECK_FALSE(core::readWhole("").has_value());
    CHECK_FALSE(core::readWhole("12a").has_value());
    CHECK_FALSE(core::readWhole(" 12").has_value());
    CHECK_FALSE(core::readWhole("1.5").has_value());
}

TEST_CASE("Fractions are read only when the text is nothing else and they fit")
{
    CHECK(core::readFraction("0.25") == 0.25f);
    CHECK(core::readFraction("-3") == -3.0f);
    CHECK_FALSE(core::readFraction("").has_value());
    CHECK_FALSE(core::readFraction("0.5m").has_value());
    CHECK_FALSE(core::readFraction("1e99").has_value());
    CHECK_FALSE(core::readFraction("nan").has_value());
}

TEST_CASE("Two numbers are read with what's between them")
{
    CHECK(core::readPair("16x20", 'x') == std::pair(16, 20));
    CHECK(core::readPair("3,-4", ',') == std::pair(3, -4));
    CHECK_FALSE(core::readPair("16x", 'x').has_value());
    CHECK_FALSE(core::readPair("x20", 'x').has_value());
    CHECK_FALSE(core::readPair("16x20x3", 'x').has_value());
    CHECK_FALSE(core::readPair("16,20", 'x').has_value());
    CHECK_FALSE(core::readPair("16x99999999999", 'x').has_value());
}
