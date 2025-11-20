#include <catch2/catch_test_macros.hpp>
#include <string>

#include "protocol/types/method.hpp"
#include "protocol/types/status_code.hpp"

// 测试 HttpMethod 枚举的转换功能
TEST_CASE("HttpMethod conversion functions", "[http][method]")
{
    SECTION("Convert HttpMethod enum to string")
    {
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::GET) == "GET");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::POST) == "POST");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::PUT) == "PUT");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::DELETE) == "DELETE");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::HEAD) == "HEAD");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::OPTIONS) == "OPTIONS");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::PATCH) == "PATCH");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::CONNECT) == "CONNECT");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::TRACE) == "TRACE");
    }

    SECTION("Convert string to HttpMethod enum")
    {
        std::string get_str = "GET";
        REQUIRE(HttpMethodHelper::to_enum(get_str) == HttpMethod::GET);

        std::string post_str = "POST";
        REQUIRE(HttpMethodHelper::to_enum(post_str) == HttpMethod::POST);

        std::string put_str = "PUT";
        REQUIRE(HttpMethodHelper::to_enum(put_str) == HttpMethod::PUT);

        std::string delete_str = "DELETE";
        REQUIRE(HttpMethodHelper::to_enum(delete_str) == HttpMethod::DELETE);
    }

    SECTION("Convert invalid string to HttpMethod enum should throw")
    {
        std::string invalid_str = "INVALID";
        REQUIRE_THROWS_AS(HttpMethodHelper::to_enum(invalid_str), InvalidParameterException);
    }
}

// 测试 HttpStatusCode 相关功能
TEST_CASE("HttpStatusCode conversion", "[http][status]")
{
    SECTION("Convert status code to string")
    {
        REQUIRE(http_status_code_to_string(HttpStatusCode::OK) == "200 OK");
        REQUIRE(http_status_code_to_string(HttpStatusCode::NOT_FOUND) == "404 Not Found");
        REQUIRE(http_status_code_to_string(HttpStatusCode::INTERNAL_SERVER_ERROR) == "500 Internal Server Error");
    }
}

// 简单的示例测试
TEST_CASE("Basic sanity checks", "[basic]")
{
    SECTION("Integers work as expected")
    {
        REQUIRE(1 + 1 == 2);
        REQUIRE(5 * 2 == 10);
    }

    SECTION("Strings work as expected")
    {
        std::string hello = "Hello";
        std::string world = "World";
        REQUIRE(hello + " " + world == "Hello World");
    }
}
