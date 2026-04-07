#include "TestFramework.h"
#include "../include/Train.h"
#include "../include/TrainManager.h"

/**
 * 列车模块测试
 */

void runTrainTests() {
    TestSuite suite("列车模块测试");
    
    // Train 类测试
    suite.addTest("Train构造函数", []() {
        Train train("G101", 1, 2, 8, 30, 12, 45, 553.00);
        
        ASSERT_EQ("G101", train.getTrainNo());
        ASSERT_EQ(1, train.getFromCityId());
        ASSERT_EQ(2, train.getToCityId());
        ASSERT_EQ(8, train.getDepartHour());
        ASSERT_EQ(30, train.getDepartMinute());
        ASSERT_EQ(12, train.getArriveHour());
        ASSERT_EQ(45, train.getArriveMinute());
        ASSERT_NEAR(553.00, train.getPrice(), 0.01);
    });
    
    suite.addTest("Train时间字符串格式化", []() {
        Train train("G101", 1, 2, 8, 5, 12, 30, 100.00);
        
        ASSERT_EQ("08:05", train.getDepartTimeStr());
        ASSERT_EQ("12:30", train.getArriveTimeStr());
    });
    
    suite.addTest("Train时间转分钟", []() {
        Train train("G101", 1, 2, 8, 30, 12, 45, 100.00);
        
        ASSERT_EQ(8 * 60 + 30, train.getDepartTimeMinutes());
        ASSERT_EQ(12 * 60 + 45, train.getArriveTimeMinutes());
    });
    
    suite.addTest("Train行程时间计算-同日", []() {
        Train train("G101", 1, 2, 8, 0, 12, 30, 100.00);
        
        ASSERT_EQ(4 * 60 + 30, train.getTravelTime());  // 4小时30分钟
    });
    
    suite.addTest("Train行程时间计算-跨日", []() {
        Train train("K101", 1, 2, 22, 0, 6, 0, 100.00);
        
        ASSERT_EQ(8 * 60, train.getTravelTime());  // 8小时
    });
    
    suite.addTest("Train序列化与反序列化", []() {
        Train original("G101", 1, 2, 8, 30, 12, 45, 553.50);
        std::string serialized = original.serialize();
        Train restored = Train::deserialize(serialized);
        
        ASSERT_EQ(original.getTrainNo(), restored.getTrainNo());
        ASSERT_EQ(original.getFromCityId(), restored.getFromCityId());
        ASSERT_EQ(original.getToCityId(), restored.getToCityId());
        ASSERT_EQ(original.getDepartHour(), restored.getDepartHour());
        ASSERT_EQ(original.getDepartMinute(), restored.getDepartMinute());
        ASSERT_NEAR(original.getPrice(), restored.getPrice(), 0.01);
    });
    
    // TrainManager 测试
    suite.addTest("TrainManager添加列车", []() {
        TrainManager manager;
        Train train("G101", 1, 2, 8, 0, 12, 0, 500.00);
        
        ASSERT_TRUE(manager.addTrain(train));
        ASSERT_TRUE(manager.exists("G101"));
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("TrainManager添加重复列车", []() {
        TrainManager manager;
        Train train1("G101", 1, 2, 8, 0, 12, 0, 500.00);
        Train train2("G101", 2, 3, 9, 0, 13, 0, 600.00);
        
        ASSERT_TRUE(manager.addTrain(train1));
        ASSERT_FALSE(manager.addTrain(train2));  // 重复车次
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("TrainManager删除列车", []() {
        TrainManager manager;
        Train train("G101", 1, 2, 8, 0, 12, 0, 500.00);
        manager.addTrain(train);
        
        ASSERT_TRUE(manager.removeTrain("G101"));
        ASSERT_FALSE(manager.exists("G101"));
        ASSERT_EQ(0, manager.size());
    });
    
    suite.addTest("TrainManager按车次查询", []() {
        TrainManager manager;
        Train train("G101", 1, 2, 8, 0, 12, 0, 500.00);
        manager.addTrain(train);
        
        auto found = manager.getTrainByNo("G101");
        ASSERT_TRUE(found.has_value());
        ASSERT_EQ("G101", found->getTrainNo());
        
        auto notFound = manager.getTrainByNo("G999");
        ASSERT_FALSE(notFound.has_value());
    });
    
    suite.addTest("TrainManager按出发城市查询", []() {
        TrainManager manager;
        manager.addTrain(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        manager.addTrain(Train("G102", 1, 3, 9, 0, 14, 0, 600.00));
        manager.addTrain(Train("G103", 2, 3, 10, 0, 15, 0, 400.00));
        
        auto trains = manager.getTrainsFromCity(1);
        ASSERT_EQ(2, trains.size());
    });
    
    suite.addTest("TrainManager删除城市相关列车", []() {
        TrainManager manager;
        manager.addTrain(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        manager.addTrain(Train("G102", 2, 1, 9, 0, 13, 0, 500.00));
        manager.addTrain(Train("G103", 2, 3, 10, 0, 14, 0, 400.00));
        
        manager.removeTrainsForCity(1);
        
        ASSERT_EQ(1, manager.size());
        ASSERT_TRUE(manager.exists("G103"));
        ASSERT_FALSE(manager.exists("G101"));
        ASSERT_FALSE(manager.exists("G102"));
    });
    
    suite.run();
}
