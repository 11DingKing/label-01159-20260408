#ifndef TEST_FRAMEWORK_H
#define TEST_FRAMEWORK_H

#include <string>
#include <vector>
#include <functional>
#include <iostream>
#include <sstream>
#include <chrono>
#include <iomanip>

/**
 * 轻量级测试框架
 */

// 测试结果
struct TestResult {
    std::string testName;
    bool passed;
    std::string message;
    double durationMs;
};

// 测试套件
class TestSuite {
private:
    std::string suiteName;
    std::vector<std::pair<std::string, std::function<void()>>> tests;
    std::vector<TestResult> results;
    int passedCount = 0;
    int failedCount = 0;
    
public:
    TestSuite(const std::string& name) : suiteName(name) {}
    
    void addTest(const std::string& name, std::function<void()> testFunc) {
        tests.push_back({name, testFunc});
    }
    
    void run() {
        std::cout << "\n";
        std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
        std::cout << "║ 测试套件: " << std::left << std::setw(50) << suiteName << "║\n";
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        
        for (const auto& test : tests) {
            TestResult result;
            result.testName = test.first;
            
            auto start = std::chrono::high_resolution_clock::now();
            
            try {
                test.second();
                result.passed = true;
                result.message = "OK";
                passedCount++;
            } catch (const std::exception& e) {
                result.passed = false;
                result.message = e.what();
                failedCount++;
            }
            
            auto end = std::chrono::high_resolution_clock::now();
            result.durationMs = std::chrono::duration<double, std::milli>(end - start).count();
            
            results.push_back(result);
            
            std::string status = result.passed ? "✓ PASS" : "✗ FAIL";
            std::cout << "║ " << std::left << std::setw(8) << status
                      << std::setw(40) << result.testName
                      << std::right << std::setw(8) << std::fixed << std::setprecision(2) 
                      << result.durationMs << "ms ║\n";
            
            if (!result.passed) {
                std::cout << "║   └─ " << std::left << std::setw(54) << result.message << "║\n";
            }
        }
        
        std::cout << "╠══════════════════════════════════════════════════════════════╣\n";
        std::cout << "║ 结果: " << passedCount << " 通过, " << failedCount << " 失败"
                  << std::string(44 - std::to_string(passedCount).length() - std::to_string(failedCount).length(), ' ')
                  << "║\n";
        std::cout << "╚══════════════════════════════════════════════════════════════╝\n";
    }
    
    bool allPassed() const { return failedCount == 0; }
    int getPassedCount() const { return passedCount; }
    int getFailedCount() const { return failedCount; }
};

// 断言宏
#define ASSERT_TRUE(condition) \
    if (!(condition)) { \
        throw std::runtime_error("断言失败: " #condition); \
    }

#define ASSERT_FALSE(condition) \
    if (condition) { \
        throw std::runtime_error("断言失败: " #condition " 应为 false"); \
    }

#define ASSERT_EQ(expected, actual) \
    if ((expected) != (actual)) { \
        std::ostringstream oss; \
        oss << "断言失败: 期望 " << (expected) << ", 实际 " << (actual); \
        throw std::runtime_error(oss.str()); \
    }

#define ASSERT_NE(val1, val2) \
    if ((val1) == (val2)) { \
        throw std::runtime_error("断言失败: 值不应相等"); \
    }

#define ASSERT_GT(val1, val2) \
    if (!((val1) > (val2))) { \
        std::ostringstream oss; \
        oss << "断言失败: " << (val1) << " 应大于 " << (val2); \
        throw std::runtime_error(oss.str()); \
    }

#define ASSERT_GE(val1, val2) \
    if (!((val1) >= (val2))) { \
        std::ostringstream oss; \
        oss << "断言失败: " << (val1) << " 应大于等于 " << (val2); \
        throw std::runtime_error(oss.str()); \
    }

#define ASSERT_LT(val1, val2) \
    if (!((val1) < (val2))) { \
        std::ostringstream oss; \
        oss << "断言失败: " << (val1) << " 应小于 " << (val2); \
        throw std::runtime_error(oss.str()); \
    }

#define ASSERT_NEAR(expected, actual, tolerance) \
    if (std::abs((expected) - (actual)) > (tolerance)) { \
        std::ostringstream oss; \
        oss << "断言失败: " << (actual) << " 不在 " << (expected) << " ± " << (tolerance) << " 范围内"; \
        throw std::runtime_error(oss.str()); \
    }

#define ASSERT_THROWS(expression, exceptionType) \
    { \
        bool caught = false; \
        try { expression; } \
        catch (const exceptionType&) { caught = true; } \
        catch (...) {} \
        if (!caught) { \
            throw std::runtime_error("断言失败: 应抛出 " #exceptionType); \
        } \
    }

#endif // TEST_FRAMEWORK_H
