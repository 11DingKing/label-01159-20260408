#include <iostream>
#include <locale>
#include <cstdio>
#include "CityManager.h"
#include "TrainManager.h"
#include "FlightManager.h"
#include "ConsoleUI.h"
#include "Logger.h"

/**
 * 全国交通咨询模拟系统
 * 
 * 功能：
 * 1. 城市信息管理（添加、删除）
 * 2. 列车时刻表管理（添加、删除）
 * 3. 航班时刻表管理（添加、删除）
 * 4. 最优路径查询（最快到达、最省钱）
 * 5. 支持火车和飞机两种交通工具
 * 
 * 算法：
 * - 图存储：邻接表
 * - 最短路径：Dijkstra算法
 * - 时间计算：考虑等待时间和跨天情况
 */

int main() {
    // 立即输出测试 - 调试用
    fprintf(stderr, "=== 程序启动 ===\n");
    fflush(stderr);
    
    // 禁用输出缓冲，确保立即显示
    std::cout.setf(std::ios::unitbuf);
    std::cerr.setf(std::ios::unitbuf);
    setvbuf(stdout, nullptr, _IONBF, 0);
    
    std::cerr << "初始化中..." << std::endl;
    
    // 跳过日志系统，直接运行
    std::cerr << "跳过日志初始化..." << std::endl;
    
    // 设置中文环境 - 在 Alpine/musl 环境下跳过
    // try {
    //     std::locale::global(std::locale(""));
    //     LOG_DEBUG("Main", "中文环境设置成功");
    // } catch (...) {
    //     LOG_WARN("Main", "中文环境设置失败，使用默认locale");
    // }
    
    std::cerr << "创建管理器..." << std::endl;
    
    // 创建管理器
    CityManager cityManager;
    std::cerr << "CityManager 创建完成" << std::endl;
    TrainManager trainManager;
    std::cerr << "TrainManager 创建完成" << std::endl;
    FlightManager flightManager;
    std::cerr << "FlightManager 创建完成" << std::endl;
    
    // 创建并运行控制台界面
    std::cerr << "创建 UI..." << std::endl;
    ConsoleUI ui(cityManager, trainManager, flightManager);
    std::cerr << "启动 UI..." << std::endl;
    ui.run();
    
    LOG_INFO("Main", "系统正常退出");
    Logger::getInstance().shutdown();
    
    return 0;
}
