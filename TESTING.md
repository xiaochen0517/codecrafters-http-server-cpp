# Catch2 单元测试配置指南

本文档说明如何在项目中配置和使用 Catch2 v3.5.4 进行单元测试。

## 配置步骤

### 1. 添加 Catch2 依赖（已完成）

在 `vcpkg.json` 中添加 Catch2 依赖：
```json
{
  "dependencies": [
    "boost-algorithm",
    "pthreads",
    "zlib",
    "catch2"
  ]
}
```

### 2. 安装依赖（已完成）

```bash
vcpkg install
```

### 3. 创建测试目录结构（已完成）

```
tests/
├── test_protocol.cpp    # 协议模块测试
└── [更多测试文件...]
```

### 4. 配置 CMakeLists.txt（已完成）

在 `CMakeLists.txt` 中添加以下配置：

```cmake
# 查找 Catch2 包
find_package(Catch2 3 REQUIRED)

# 启用测试
enable_testing()

# 收集测试源文件
file(GLOB_RECURSE TEST_SOURCE_FILES tests/*.cpp)
file(GLOB_RECURSE LIB_SOURCE_FILES 
    src/protocol/*.cpp 
    src/protocol/*.hpp 
    include/*.cpp 
    include/*.hpp
)

# 创建测试可执行文件
add_executable(http-server-tests ${TEST_SOURCE_FILES} ${LIB_SOURCE_FILES})

# 链接库
target_link_libraries(http-server-tests PRIVATE 
    Catch2::Catch2WithMain  # 包含 Catch2 的 main 函数
    Threads::Threads 
    ZLIB::ZLIB 
    Boost::boost
)

# 使用 CTest 自动发现测试
include(CTest)
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)
catch_discover_tests(http-server-tests)
```

### 5. 编写测试用例

在 `tests/` 目录下创建测试文件。示例：

```cpp
#include <catch2/catch_test_macros.hpp>
#include "protocol/method.hpp"

TEST_CASE("HttpMethod conversion", "[http][method]")
{
    SECTION("Convert enum to string")
    {
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::GET) == "GET");
        REQUIRE(HttpMethodHelper::to_string(HttpMethod::POST) == "POST");
    }
    
    SECTION("Convert string to enum")
    {
        std::string method = "GET";
        REQUIRE(HttpMethodHelper::to_enum(method) == HttpMethod::GET);
    }
}
```

## 构建和运行测试

### 重新配置项目

```bash
# 清理旧的构建文件
rm -rf build

# 创建构建目录
mkdir build
cd build

# 配置 CMake
cmake ..

# 编译项目（包括测试）
make
```

### 运行所有测试

```bash
# 方式 1: 使用 CTest
cd build
ctest --output-on-failure

# 方式 2: 直接运行测试可执行文件
./http-server-tests

# 方式 3: 运行特定标签的测试
./http-server-tests "[http]"
```

### 运行特定测试

```bash
# 运行名称包含 "HttpMethod" 的测试
./http-server-tests "HttpMethod"

# 运行带有 [method] 标签的测试
./http-server-tests "[method]"

# 列出所有测试
./http-server-tests --list-tests

# 查看详细输出
./http-server-tests -s
```

## Catch2 常用宏

### 断言宏

- `REQUIRE(expression)` - 必须满足的条件，失败则终止测试
- `CHECK(expression)` - 检查条件，失败但继续执行
- `REQUIRE_FALSE(expression)` - 要求表达式为 false
- `REQUIRE_THROWS(expression)` - 要求抛出异常
- `REQUIRE_THROWS_AS(expression, exception_type)` - 要求抛出特定类型异常
- `REQUIRE_NOTHROW(expression)` - 要求不抛出异常

### 组织测试

- `TEST_CASE("description", "[tags]")` - 定义测试用例
- `SECTION("description")` - 测试用例中的子部分
- `SCENARIO("description", "[tags]")` - BDD 风格的测试场景

## 项目结构

```
.
├── CMakeLists.txt           # CMake 配置文件
├── vcpkg.json              # vcpkg 依赖配置
├── include/                # 头文件
│   ├── base/
│   └── protocol/
├── src/                    # 源文件
│   ├── main.cpp           # 主程序入口
│   └── protocol/          # 协议实现
├── tests/                  # 测试文件目录
│   └── test_protocol.cpp  # 协议测试
└── build/                  # 构建目录
    ├── http-server        # 主程序可执行文件
    └── http-server-tests  # 测试可执行文件
```

## 测试最佳实践

1. **一个测试一个关注点** - 每个测试应该只测试一个功能点
2. **使用描述性的名称** - 测试名称应清楚说明测试内容
3. **使用标签组织** - 使用 `[tag]` 对测试进行分类
4. **独立的测试** - 测试之间不应有依赖关系
5. **使用 SECTION** - 使用 SECTION 组织相关的测试场景
6. **测试边界条件** - 包括正常情况、边界情况和异常情况

## 持续集成

在 CI/CD 流水线中运行测试：

```bash
# 构建
cmake -B build -S .
cmake --build build

# 运行测试
cd build
ctest --output-on-failure --verbose
```

## 下一步

1. 为更多模块添加测试用例
2. 增加代码覆盖率测试
3. 集成到 CI/CD 流程
4. 添加性能测试
5. 编写集成测试

## 参考资源

- [Catch2 官方文档](https://github.com/catchorg/Catch2)
- [Catch2 教程](https://github.com/catchorg/Catch2/blob/devel/docs/tutorial.md)
- [CMake 文档](https://cmake.org/documentation/)
