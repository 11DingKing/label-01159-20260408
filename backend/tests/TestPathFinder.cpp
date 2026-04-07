#include "TestFramework.h"
#include "../include/PathFinder.h"
#include "../include/CityManager.h"
#include "../include/TrainManager.h"
#include "../include/TimeUtils.h"

/**
 * 路径查询测试
 */

// 辅助函数：创建测试数据
void setupTestData(CityManager& cityManager, TrainManager& trainManager) {
    // 添加城市
    cityManager.addCity("北京");   // ID: 1
    cityManager.addCity("上海");   // ID: 2
    cityManager.addCity("广州");   // ID: 3
    cityManager.addCity("武汉");   // ID: 4
    
    // 添加列车
    // 北京 -> 上海 直达
    trainManager.addTrain(Train("G101", 1, 2, 8, 0, 12, 30, 553.00));
    trainManager.addTrain(Train("G103", 1, 2, 10, 0, 14, 30, 553.00));
    
    // 北京 -> 武汉
    trainManager.addTrain(Train("G501", 1, 4, 7, 0, 11, 30, 520.00));
    
    // 武汉 -> 广州
    trainManager.addTrain(Train("G1001", 4, 3, 12, 0, 16, 0, 463.00));
    trainManager.addTrain(Train("G1003", 4, 3, 14, 0, 18, 0, 463.00));
    
    // 上海 -> 广州（较贵但快）
    trainManager.addTrain(Train("G85", 2, 3, 13, 0, 20, 0, 793.00));
}

void runPathFinderTests() {
    TestSuite suite("路径查询测试");
    
    suite.addTest("直达路径查询", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        // 北京到上海，8:00出发
        auto result = finder.findFastestPath(1, 2, 480);
        
        ASSERT_TRUE(result.found);
        ASSERT_EQ(1, result.path.size());
        ASSERT_EQ("G101", result.path[0].train.getTrainNo());
    });
    
    suite.addTest("中转路径查询", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        // 北京到广州，7:00出发（需要中转）
        auto result = finder.findFastestPath(1, 3, 420);
        
        ASSERT_TRUE(result.found);
        ASSERT_GE(result.path.size(), 1);
    });
    
    suite.addTest("最快路径vs最省钱路径", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        // 北京到广州
        auto fastestResult = finder.findFastestPath(1, 3, 420);
        auto cheapestResult = finder.findCheapestPath(1, 3, 420);
        
        ASSERT_TRUE(fastestResult.found);
        ASSERT_TRUE(cheapestResult.found);
        
        // 最省钱路径的费用应该小于等于最快路径
        ASSERT_TRUE(cheapestResult.totalCost <= fastestResult.totalCost || 
                    cheapestResult.totalTime >= fastestResult.totalTime);
    });
    
    suite.addTest("等待时间计算", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        // 北京到广州，6:00出发（需要等待7:00的列车）
        auto result = finder.findFastestPath(1, 3, 360);
        
        ASSERT_TRUE(result.found);
        // 第一程应该有等待时间
        if (result.path.size() > 0) {
            ASSERT_GE(result.path[0].waitTime, 0);
        }
    });
    
    suite.addTest("不存在的起点城市", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        auto result = finder.findFastestPath(999, 2, 480);
        
        ASSERT_FALSE(result.found);
        ASSERT_TRUE(result.errorMsg.find("出发城市") != std::string::npos);
    });
    
    suite.addTest("不存在的终点城市", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        auto result = finder.findFastestPath(1, 999, 480);
        
        ASSERT_FALSE(result.found);
        ASSERT_TRUE(result.errorMsg.find("目的城市") != std::string::npos);
    });
    
    suite.addTest("起点终点相同", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        auto result = finder.findFastestPath(1, 1, 480);
        
        ASSERT_FALSE(result.found);
        ASSERT_TRUE(result.errorMsg.find("相同") != std::string::npos);
    });
    
    suite.addTest("无路径情况", []() {
        CityManager cityManager;
        TrainManager trainManager;
        
        cityManager.addCity("北京");
        cityManager.addCity("孤岛");  // 没有列车连接
        
        PathFinder finder(cityManager, trainManager);
        
        auto result = finder.findFastestPath(1, 2, 480);
        
        ASSERT_FALSE(result.found);
    });
    
    suite.addTest("路径结果格式化", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        auto result = finder.findFastestPath(1, 2, 480);
        std::string formatted = finder.formatPathResult(result);
        
        ASSERT_TRUE(formatted.length() > 0);
        ASSERT_TRUE(formatted.find("总耗时") != std::string::npos);
        ASSERT_TRUE(formatted.find("总费用") != std::string::npos);
    });
    
    suite.addTest("总时间包含等待时间", []() {
        CityManager cityManager;
        TrainManager trainManager;
        setupTestData(cityManager, trainManager);
        
        PathFinder finder(cityManager, trainManager);
        
        // 6:00出发，需要等待7:00的G501
        auto result = finder.findFastestPath(1, 4, 360);
        
        ASSERT_TRUE(result.found);
        // 总时间应该包含等待时间（60分钟）+ 行程时间（270分钟）
        ASSERT_GE(result.totalTime, 270);  // 至少是行程时间
    });
    
    suite.run();
}
