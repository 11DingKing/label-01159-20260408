#include <iostream>
#include <cstdlib>
#include "TestFramework.h"

// 声明各模块测试函数
void runCityTests();
void runTrainTests();
void runFlightTests();
void runTimeUtilsTests();
void runGraphTests();
void runPathFinderTests();

/**
 * 测试主程序
 */
int main(int argc, char* argv[]) {
    std::cout << R"(
╔══════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║                     全国交通咨询模拟系统 - 单元测试                          ║
║                     Unit Test Suite v2.0.0                                   ║
║                                                                              ║
╚══════════════════════════════════════════════════════════════════════════════╝
)" << std::endl;

    int totalPassed = 0;
    int totalFailed = 0;
    
    // 运行所有测试套件
    std::cout << "\n[1/6] 运行城市模块测试...\n";
    runCityTests();
    
    std::cout << "\n[2/6] 运行列车模块测试...\n";
    runTrainTests();
    
    std::cout << "\n[3/6] 运行航班模块测试...\n";
    runFlightTests();
    
    std::cout << "\n[4/6] 运行时间工具测试...\n";
    runTimeUtilsTests();
    
    std::cout << "\n[5/6] 运行图结构测试...\n";
    runGraphTests();
    
    std::cout << "\n[6/6] 运行路径查询测试...\n";
    runPathFinderTests();
    
    std::cout << R"(

╔══════════════════════════════════════════════════════════════════════════════╗
║                              测试执行完成                                    ║
╚══════════════════════════════════════════════════════════════════════════════╝
)" << std::endl;

    return 0;
}
