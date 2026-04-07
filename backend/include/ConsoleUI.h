#ifndef CONSOLE_UI_H
#define CONSOLE_UI_H

#include <string>
#include <climits>
#include "CityManager.h"
#include "TrainManager.h"
#include "FlightManager.h"
#include "PathFinder.h"
#include "TransportType.h"

/**
 * 控制台界面类 - 处理用户交互
 */
class ConsoleUI {
private:
    CityManager& cityManager;
    TrainManager& trainManager;
    FlightManager& flightManager;
    bool running;
    
    // 显示主菜单
    void showMainMenu();
    
    // 城市管理子菜单
    void cityManagementMenu();
    void addCityDialog();
    void removeCityDialog();
    void listCities();
    
    // 列车管理子菜单
    void trainManagementMenu();
    void addTrainDialog();
    void removeTrainDialog();
    void listTrains();
    
    // 航班管理子菜单
    void flightManagementMenu();
    void addFlightDialog();
    void removeFlightDialog();
    void listFlights();
    
    // 路径查询
    void pathQueryMenu();
    
    // 辅助方法
    void clearScreen();
    void waitForEnter();
    int readInt(const std::string& prompt, int min = INT_MIN, int max = INT_MAX);
    double readDouble(const std::string& prompt);
    std::string readString(const std::string& prompt);
    int readTime(const std::string& prompt);  // 读取时间，返回分钟数
    
    // 打印分隔线
    void printSeparator(char ch = '=', int length = 50);
    void printHeader(const std::string& title);
    
public:
    ConsoleUI(CityManager& cityManager, TrainManager& trainManager, FlightManager& flightManager);
    
    // 运行主循环
    void run();
    
    // 显示欢迎信息
    void showWelcome();
    
    // 显示退出信息
    void showGoodbye();
};

#endif // CONSOLE_UI_H
