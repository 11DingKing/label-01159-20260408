#include "ConsoleUI.h"
#include "TimeUtils.h"
#include "Logger.h"
#include <iostream>
#include <limits>
#include <iomanip>

ConsoleUI::ConsoleUI(CityManager& cityManager, TrainManager& trainManager, FlightManager& flightManager)
    : cityManager(cityManager), trainManager(trainManager), flightManager(flightManager), running(true) {}

void ConsoleUI::run() {
    showWelcome();
    
    while (running) {
        showMainMenu();
        
        int choice = readInt("请选择操作", 0, 6);
        
        switch (choice) {
            case 1:
                cityManagementMenu();
                break;
            case 2:
                trainManagementMenu();
                break;
            case 3:
                flightManagementMenu();
                break;
            case 4:
                pathQueryMenu();
                break;
            case 5:
                // 保存数据
                cityManager.saveToFile("data/cities.dat");
                trainManager.saveToFile("data/trains.dat");
                flightManager.saveToFile("data/flights.dat");
                std::cout << "\n数据已保存！\n";
                waitForEnter();
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "无效选择，请重试\n";
        }
    }
    
    showGoodbye();
}

void ConsoleUI::showWelcome() {
    clearScreen();
    std::cout << R"(
╔══════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║                     全 国 交 通 咨 询 模 拟 系 统                            ║
║                     National Traffic Consultation                            ║
║                                                                              ║
║                              Version 2.0.0                                   ║
║                      支持火车和飞机两种交通工具                              ║
║                                                                              ║
╚══════════════════════════════════════════════════════════════════════════════╝
)" << std::endl;
    
    std::cout << "系统正在初始化...\n" << std::endl;
    
    // 尝试加载数据
    cityManager.loadFromFile("data/cities.dat");
    trainManager.loadFromFile("data/trains.dat");
    flightManager.loadFromFile("data/flights.dat");
    
    // 如果没有数据，加载初始数据
    if (cityManager.size() == 0) {
        std::cout << "未找到已保存数据，加载初始数据...\n";
        cityManager.loadFromFile("data/init_cities.txt");
        trainManager.loadFromFile("data/init_trains.txt");
        flightManager.loadFromFile("data/init_flights.txt");
    }
    
    std::cout << "\n当前系统中有 " << cityManager.size() << " 个城市，" 
              << trainManager.size() << " 趟列车，"
              << flightManager.size() << " 个航班\n" << std::endl;
    
    waitForEnter();
}

void ConsoleUI::showGoodbye() {
    clearScreen();
    std::cout << R"(
╔══════════════════════════════════════════════════════════════════════════════╗
║                                                                              ║
║                          感谢使用交通咨询系统！                              ║
║                              再见！                                          ║
║                                                                              ║
╚══════════════════════════════════════════════════════════════════════════════╝
)" << std::endl;
}

void ConsoleUI::showMainMenu() {
    clearScreen();
    printHeader("主菜单");
    
    std::cout << "\n";
    std::cout << "  [1] 城市管理\n";
    std::cout << "  [2] 列车时刻表管理\n";
    std::cout << "  [3] 航班时刻表管理\n";
    std::cout << "  [4] 路径查询\n";
    std::cout << "  [5] 保存数据\n";
    std::cout << "  [0] 退出系统\n";
    std::cout << "\n";
    printSeparator('-');
}

// ==================== 城市管理 ====================

void ConsoleUI::cityManagementMenu() {
    bool back = false;
    
    while (!back) {
        clearScreen();
        printHeader("城市管理");
        
        std::cout << "\n";
        std::cout << "  [1] 添加城市\n";
        std::cout << "  [2] 删除城市\n";
        std::cout << "  [3] 查看城市列表\n";
        std::cout << "  [0] 返回主菜单\n";
        std::cout << "\n";
        printSeparator('-');
        
        int choice = readInt("请选择操作", 0, 3);
        
        switch (choice) {
            case 1: addCityDialog(); break;
            case 2: removeCityDialog(); break;
            case 3: listCities(); waitForEnter(); break;
            case 0: back = true; break;
        }
    }
}

void ConsoleUI::addCityDialog() {
    clearScreen();
    printHeader("添加城市");
    
    std::string name = readString("请输入城市名称");
    
    if (name.empty()) {
        std::cout << "\n城市名称不能为空！\n";
        waitForEnter();
        return;
    }
    
    if (cityManager.existsByName(name)) {
        std::cout << "\n城市 \"" << name << "\" 已存在！\n";
        waitForEnter();
        return;
    }
    
    int id = cityManager.addCity(name);
    if (id > 0) {
        std::cout << "\n✓ 城市添加成功！ID: " << id << "\n";
    } else {
        std::cout << "\n✗ 城市添加失败！\n";
    }
    
    waitForEnter();
}

void ConsoleUI::removeCityDialog() {
    clearScreen();
    printHeader("删除城市");
    
    listCities();
    
    int id = readInt("请输入要删除的城市ID (0取消)", 0, 9999);
    
    if (id == 0) return;
    
    auto city = cityManager.getCityById(id);
    if (!city) {
        std::cout << "\n城市ID " << id << " 不存在！\n";
        waitForEnter();
        return;
    }
    
    std::cout << "\n确定要删除城市 \"" << city->getName() << "\" 吗？\n";
    std::cout << "警告：与该城市相关的所有列车和航班也将被删除！\n";
    std::string confirm = readString("输入 'yes' 确认删除");
    
    if (confirm == "yes") {
        trainManager.removeTrainsForCity(id);
        flightManager.removeFlightsForCity(id);
        if (cityManager.removeCity(id)) {
            std::cout << "\n✓ 城市及相关列车、航班已删除！\n";
        } else {
            std::cout << "\n✗ 删除失败！\n";
        }
    } else {
        std::cout << "\n已取消删除。\n";
    }
    
    waitForEnter();
}

void ConsoleUI::listCities() {
    std::cout << "\n";
    printSeparator('=');
    std::cout << "城市列表 (共 " << cityManager.size() << " 个)\n";
    printSeparator('-');
    
    auto cities = cityManager.getAllCities();
    
    if (cities.empty()) {
        std::cout << "  (暂无城市数据)\n";
    } else {
        for (const auto& city : cities) {
            std::cout << "  " << city << "\n";
        }
    }
    
    printSeparator('=');
    std::cout << "\n";
}

// ==================== 列车管理 ====================

void ConsoleUI::trainManagementMenu() {
    bool back = false;
    
    while (!back) {
        clearScreen();
        printHeader("列车时刻表管理");
        
        std::cout << "\n";
        std::cout << "  [1] 添加列车\n";
        std::cout << "  [2] 删除列车\n";
        std::cout << "  [3] 查看列车时刻表\n";
        std::cout << "  [0] 返回主菜单\n";
        std::cout << "\n";
        printSeparator('-');
        
        int choice = readInt("请选择操作", 0, 3);
        
        switch (choice) {
            case 1: addTrainDialog(); break;
            case 2: removeTrainDialog(); break;
            case 3: listTrains(); waitForEnter(); break;
            case 0: back = true; break;
        }
    }
}

void ConsoleUI::addTrainDialog() {
    clearScreen();
    printHeader("添加列车");
    
    listCities();
    
    std::string trainNo = readString("请输入车次号 (如 G101)");
    if (trainNo.empty()) {
        std::cout << "\n车次号不能为空！\n";
        waitForEnter();
        return;
    }
    
    if (trainManager.exists(trainNo)) {
        std::cout << "\n车次 " << trainNo << " 已存在！\n";
        waitForEnter();
        return;
    }
    
    int fromId = readInt("请输入出发城市ID", 1, 9999);
    if (!cityManager.exists(fromId)) {
        std::cout << "\n出发城市不存在！\n";
        waitForEnter();
        return;
    }
    
    int toId = readInt("请输入到达城市ID", 1, 9999);
    if (!cityManager.exists(toId)) {
        std::cout << "\n到达城市不存在！\n";
        waitForEnter();
        return;
    }
    
    if (fromId == toId) {
        std::cout << "\n出发城市和到达城市不能相同！\n";
        waitForEnter();
        return;
    }
    
    int departTime = readTime("请输入出发时间 (格式 HH:MM)");
    int arriveTime = readTime("请输入到达时间 (格式 HH:MM)");
    
    double price = readDouble("请输入票价");
    if (price < 0) {
        std::cout << "\n票价不能为负数！\n";
        waitForEnter();
        return;
    }
    
    Train train(trainNo, fromId, toId,
                departTime / 60, departTime % 60,
                arriveTime / 60, arriveTime % 60,
                price);
    
    if (trainManager.addTrain(train)) {
        std::cout << "\n✓ 列车添加成功！\n";
        std::cout << "  " << train << "\n";
        
        auto fromCity = cityManager.getCityById(fromId);
        auto toCity = cityManager.getCityById(toId);
        std::cout << "  " << (fromCity ? fromCity->getName() : "?") 
                  << " -> " << (toCity ? toCity->getName() : "?") << "\n";
    } else {
        std::cout << "\n✗ 列车添加失败！\n";
    }
    
    waitForEnter();
}

void ConsoleUI::removeTrainDialog() {
    clearScreen();
    printHeader("删除列车");
    
    listTrains();
    
    std::string trainNo = readString("请输入要删除的车次号 (输入空取消)");
    
    if (trainNo.empty()) return;
    
    auto train = trainManager.getTrainByNo(trainNo);
    if (!train) {
        std::cout << "\n车次 " << trainNo << " 不存在！\n";
        waitForEnter();
        return;
    }
    
    std::cout << "\n确定要删除列车 " << *train << " 吗？\n";
    std::string confirm = readString("输入 'yes' 确认删除");
    
    if (confirm == "yes") {
        if (trainManager.removeTrain(trainNo)) {
            std::cout << "\n✓ 列车已删除！\n";
        } else {
            std::cout << "\n✗ 删除失败！\n";
        }
    } else {
        std::cout << "\n已取消删除。\n";
    }
    
    waitForEnter();
}

void ConsoleUI::listTrains() {
    std::cout << "\n";
    printSeparator('=');
    std::cout << "列车时刻表 (共 " << trainManager.size() << " 趟)\n";
    printSeparator('-');
    
    auto trains = trainManager.getAllTrains();
    
    if (trains.empty()) {
        std::cout << "  (暂无列车数据)\n";
    } else {
        std::cout << std::left 
                  << std::setw(10) << "车次"
                  << std::setw(12) << "出发城市"
                  << std::setw(12) << "到达城市"
                  << std::setw(8) << "出发"
                  << std::setw(8) << "到达"
                  << std::setw(10) << "票价"
                  << "\n";
        printSeparator('-');
        
        for (const auto& train : trains) {
            auto fromCity = cityManager.getCityById(train.getFromCityId());
            auto toCity = cityManager.getCityById(train.getToCityId());
            
            std::cout << std::left
                      << std::setw(10) << train.getTrainNo()
                      << std::setw(12) << (fromCity ? fromCity->getName() : "?")
                      << std::setw(12) << (toCity ? toCity->getName() : "?")
                      << std::setw(8) << train.getDepartTimeStr()
                      << std::setw(8) << train.getArriveTimeStr()
                      << "￥" << std::fixed << std::setprecision(2) << train.getPrice()
                      << "\n";
        }
    }
    
    printSeparator('=');
    std::cout << "\n";
}

// ==================== 航班管理 ====================

void ConsoleUI::flightManagementMenu() {
    bool back = false;
    
    while (!back) {
        clearScreen();
        printHeader("航班时刻表管理");
        
        std::cout << "\n";
        std::cout << "  [1] 添加航班\n";
        std::cout << "  [2] 删除航班\n";
        std::cout << "  [3] 查看航班时刻表\n";
        std::cout << "  [0] 返回主菜单\n";
        std::cout << "\n";
        printSeparator('-');
        
        int choice = readInt("请选择操作", 0, 3);
        
        switch (choice) {
            case 1: addFlightDialog(); break;
            case 2: removeFlightDialog(); break;
            case 3: listFlights(); waitForEnter(); break;
            case 0: back = true; break;
        }
    }
}

void ConsoleUI::addFlightDialog() {
    clearScreen();
    printHeader("添加航班");
    
    listCities();
    
    std::string flightNo = readString("请输入航班号 (如 CA1501)");
    if (flightNo.empty()) {
        std::cout << "\n航班号不能为空！\n";
        waitForEnter();
        return;
    }
    
    if (flightManager.exists(flightNo)) {
        std::cout << "\n航班 " << flightNo << " 已存在！\n";
        waitForEnter();
        return;
    }
    
    int fromId = readInt("请输入出发城市ID", 1, 9999);
    if (!cityManager.exists(fromId)) {
        std::cout << "\n出发城市不存在！\n";
        waitForEnter();
        return;
    }
    
    int toId = readInt("请输入到达城市ID", 1, 9999);
    if (!cityManager.exists(toId)) {
        std::cout << "\n到达城市不存在！\n";
        waitForEnter();
        return;
    }
    
    if (fromId == toId) {
        std::cout << "\n出发城市和到达城市不能相同！\n";
        waitForEnter();
        return;
    }
    
    int departTime = readTime("请输入出发时间 (格式 HH:MM)");
    int arriveTime = readTime("请输入到达时间 (格式 HH:MM)");
    
    double price = readDouble("请输入票价");
    if (price < 0) {
        std::cout << "\n票价不能为负数！\n";
        waitForEnter();
        return;
    }
    
    Flight flight(flightNo, fromId, toId,
                  departTime / 60, departTime % 60,
                  arriveTime / 60, arriveTime % 60,
                  price);
    
    if (flightManager.addFlight(flight)) {
        std::cout << "\n✓ 航班添加成功！\n";
        std::cout << "  " << flight << "\n";
        
        auto fromCity = cityManager.getCityById(fromId);
        auto toCity = cityManager.getCityById(toId);
        std::cout << "  " << (fromCity ? fromCity->getName() : "?") 
                  << " -> " << (toCity ? toCity->getName() : "?") << "\n";
    } else {
        std::cout << "\n✗ 航班添加失败！\n";
    }
    
    waitForEnter();
}

void ConsoleUI::removeFlightDialog() {
    clearScreen();
    printHeader("删除航班");
    
    listFlights();
    
    std::string flightNo = readString("请输入要删除的航班号 (输入空取消)");
    
    if (flightNo.empty()) return;
    
    auto flight = flightManager.getFlightByNo(flightNo);
    if (!flight) {
        std::cout << "\n航班 " << flightNo << " 不存在！\n";
        waitForEnter();
        return;
    }
    
    std::cout << "\n确定要删除航班 " << *flight << " 吗？\n";
    std::string confirm = readString("输入 'yes' 确认删除");
    
    if (confirm == "yes") {
        if (flightManager.removeFlight(flightNo)) {
            std::cout << "\n✓ 航班已删除！\n";
        } else {
            std::cout << "\n✗ 删除失败！\n";
        }
    } else {
        std::cout << "\n已取消删除。\n";
    }
    
    waitForEnter();
}

void ConsoleUI::listFlights() {
    std::cout << "\n";
    printSeparator('=');
    std::cout << "航班时刻表 (共 " << flightManager.size() << " 个航班)\n";
    printSeparator('-');
    
    auto flights = flightManager.getAllFlights();
    
    if (flights.empty()) {
        std::cout << "  (暂无航班数据)\n";
    } else {
        std::cout << std::left 
                  << std::setw(10) << "航班号"
                  << std::setw(12) << "出发城市"
                  << std::setw(12) << "到达城市"
                  << std::setw(8) << "出发"
                  << std::setw(8) << "到达"
                  << std::setw(10) << "票价"
                  << "\n";
        printSeparator('-');
        
        for (const auto& flight : flights) {
            auto fromCity = cityManager.getCityById(flight.getFromCityId());
            auto toCity = cityManager.getCityById(flight.getToCityId());
            
            std::cout << std::left
                      << std::setw(10) << flight.getFlightNo()
                      << std::setw(12) << (fromCity ? fromCity->getName() : "?")
                      << std::setw(12) << (toCity ? toCity->getName() : "?")
                      << std::setw(8) << flight.getDepartTimeStr()
                      << std::setw(8) << flight.getArriveTimeStr()
                      << "￥" << std::fixed << std::setprecision(2) << flight.getPrice()
                      << "\n";
        }
    }
    
    printSeparator('=');
    std::cout << "\n";
}

// ==================== 路径查询 ====================

void ConsoleUI::pathQueryMenu() {
    clearScreen();
    printHeader("路径查询");
    
    listCities();
    
    // 1. 输入起始站
    int fromId = readInt("请输入出发城市ID", 1, 9999);
    if (!cityManager.exists(fromId)) {
        std::cout << "\n出发城市不存在！\n";
        waitForEnter();
        return;
    }
    
    // 2. 输入终点站
    int toId = readInt("请输入目的城市ID", 1, 9999);
    if (!cityManager.exists(toId)) {
        std::cout << "\n目的城市不存在！\n";
        waitForEnter();
        return;
    }
    
    if (fromId == toId) {
        std::cout << "\n出发城市和目的城市不能相同！\n";
        waitForEnter();
        return;
    }
    
    // 3. 选择交通工具
    std::cout << "\n选择交通工具:\n";
    std::cout << "  [1] 火车\n";
    std::cout << "  [2] 飞机\n";
    
    int transportChoice = readInt("请选择交通工具", 1, 2);
    TransportType transportType = TransportTypeUtils::fromInt(transportChoice);
    
    // 4. 选择优化策略
    std::cout << "\n选择优化策略:\n";
    std::cout << "  [1] 最快到达\n";
    std::cout << "  [2] 最省钱\n";
    
    int strategyChoice = readInt("请选择优化策略", 1, 2);
    OptimizeStrategy strategy = (strategyChoice == 1) ? 
        OptimizeStrategy::FASTEST : OptimizeStrategy::CHEAPEST;
    
    // 5. 输入出发时间
    int startTime = readTime("请输入出发时间 (格式 HH:MM)");
    
    auto fromCity = cityManager.getCityById(fromId);
    auto toCity = cityManager.getCityById(toId);
    
    std::cout << "\n正在查询从 " << (fromCity ? fromCity->getName() : "?")
              << " 到 " << (toCity ? toCity->getName() : "?")
              << " 的" << (strategy == OptimizeStrategy::FASTEST ? "最快" : "最省钱")
              << "路径 (交通工具: " << TransportTypeUtils::toString(transportType) << ")...\n";
    
    // 根据交通工具选择不同的管理器
    PathResult result;
    if (transportType == TransportType::TRAIN) {
        PathFinder finder(cityManager, trainManager);
        result = finder.findPath(fromId, toId, startTime, strategy);
        std::cout << finder.formatPathResult(result, TransportType::TRAIN);
    } else {
        PathFinder finder(cityManager, flightManager);
        result = finder.findPath(fromId, toId, startTime, strategy);
        std::cout << finder.formatPathResult(result, TransportType::FLIGHT);
    }
    
    waitForEnter();
}

// ==================== 辅助方法 ====================

void ConsoleUI::clearScreen() {
    // 在 Docker 环境下不清屏，避免显示问题
    std::cout << "\n" << std::string(60, '-') << "\n";
}

void ConsoleUI::waitForEnter() {
    std::cout << "\n按 Enter 键继续...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int ConsoleUI::readInt(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << prompt << " [" << min << "-" << max << "]: ";
        
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            
            if (value >= min && value <= max) {
                return value;
            }
            std::cout << "输入超出范围，请重试。\n";
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入数字。\n";
        }
    }
}

double ConsoleUI::readDouble(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt << ": ";
        
        if (std::cin >> value) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return value;
        } else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "输入无效，请输入数字。\n";
        }
    }
}

std::string ConsoleUI::readString(const std::string& prompt) {
    std::string value;
    std::cout << prompt << ": ";
    std::getline(std::cin, value);
    return value;
}

int ConsoleUI::readTime(const std::string& prompt) {
    while (true) {
        std::string timeStr = readString(prompt);
        
        try {
            return TimeUtils::parseTime(timeStr);
        } catch (const std::exception& e) {
            std::cout << "时间格式错误，请使用 HH:MM 格式（如 08:30）\n";
        }
    }
}

void ConsoleUI::printSeparator(char ch, int length) {
    std::cout << std::string(length, ch) << "\n";
}

void ConsoleUI::printHeader(const std::string& title) {
    printSeparator('=');
    std::cout << "  " << title << "\n";
    printSeparator('=');
}
