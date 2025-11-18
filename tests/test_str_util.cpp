#include <catch2/catch_test_macros.hpp>
#include <string>

#include "util/str_util.hpp"

TEST_CASE("StrUtil::trim removes leading and trailing whitespace", "[str_util][trim]")
{
    REQUIRE(StrUtil::trim("   Hello, World!   ") == "Hello, World!");
    REQUIRE(StrUtil::trim("\n\t  Hello, World! \r\n") == "Hello, World!");
    REQUIRE(StrUtil::trim("NoWhitespace") == "NoWhitespace");
    REQUIRE(StrUtil::trim("    ") == "");
    REQUIRE(StrUtil::trim("") == "");
}

TEST_CASE("StrUtil::split splits string by single character delimiter", "[str_util][split][char]")
{
    std::string str = "apple,banana,cherry";
    auto result = StrUtil::split(str, ',');
    REQUIRE(result.size() == 3);
    REQUIRE(result[0] == "apple");
    REQUIRE(result[1] == "banana");
    REQUIRE(result[2] == "cherry");

    str = "one;two;three;four";
    result = StrUtil::split(str, ';');
    REQUIRE(result.size() == 4);
    REQUIRE(result[0] == "one");
    REQUIRE(result[1] == "two");
    REQUIRE(result[2] == "three");
    REQUIRE(result[3] == "four");

    str = "/";
    result = StrUtil::split(str, '/');
    REQUIRE(result.size() == 2);
    REQUIRE(result[0] == "");
    REQUIRE(result[1] == "");

    str = "/test/path/for/splitting";
    result = StrUtil::split(str, '/');
    REQUIRE(result.size() == 5);
    REQUIRE(result[0] == "");
    REQUIRE(result[1] == "test");
    REQUIRE(result[2] == "path");
    REQUIRE(result[3] == "for");
    REQUIRE(result[4] == "splitting");
}

TEST_CASE("StrUtil::split splits string by string delimiter", "[str_util][split][string]")
{
    std::string str = "apple--banana--cherry";
    auto result = StrUtil::split(str, "--");
    REQUIRE(result.size() == 3);
    REQUIRE(result[0] == "apple");
    REQUIRE(result[1] == "banana");
    REQUIRE(result[2] == "cherry");

    str = "one<>two<>three<>four";
    result = StrUtil::split(str, "<>");
    REQUIRE(result.size() == 4);
    REQUIRE(result[0] == "one");
    REQUIRE(result[1] == "two");
    REQUIRE(result[2] == "three");
    REQUIRE(result[3] == "four");

    str = "line1\r\nline2\r\nline3";
    result = StrUtil::split(str, "\r\n");
    REQUIRE(result.size() == 3);
    REQUIRE(result[0] == "line1");
    REQUIRE(result[1] == "line2");
    REQUIRE(result[2] == "line3");
}