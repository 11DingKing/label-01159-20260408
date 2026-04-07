#include "TestFramework.h"
#include "../include/Flight.h"
#include "../include/FlightManager.h"

/**
 * 航班模块测试
 */

void runFlightTests() {
    TestSuite suite("航班模块测试");
    
    // Flight 类测试
    suite.addTest("Flight构造函数", []() {
        Flight flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00);
        
        ASSERT_EQ("CA1501", flight.getFlightNo());
        ASSERT_EQ(1, flight.getFromCityId());
        ASSERT_EQ(2, flight.getToCityId());
        ASSERT_EQ(7, flight.getDepartHour());
        ASSERT_EQ(0, flight.getDepartMinute());
        ASSERT_EQ(9, flight.getArriveHour());
        ASSERT_EQ(10, flight.getArriveMinute());
        ASSERT_NEAR(1080.00, flight.getPrice(), 0.01);
    });
    
    suite.addTest("Flight时间字符串格式化", []() {
        Flight flight("CA1501", 1, 2, 7, 5, 9, 30, 1000.00);
        
        ASSERT_EQ("07:05", flight.getDepartTimeStr());
        ASSERT_EQ("09:30", flight.getArriveTimeStr());
    });
    
    suite.addTest("Flight飞行时间计算", []() {
        Flight flight("CA1501", 1, 2, 7, 0, 9, 10, 1000.00);
        
        ASSERT_EQ(2 * 60 + 10, flight.getFlightTime());  // 2小时10分钟
    });
    
    suite.addTest("Flight序列化与反序列化", []() {
        Flight original("CA1501", 1, 2, 7, 0, 9, 10, 1080.50);
        std::string serialized = original.serialize();
        Flight restored = Flight::deserialize(serialized);
        
        ASSERT_EQ(original.getFlightNo(), restored.getFlightNo());
        ASSERT_EQ(original.getFromCityId(), restored.getFromCityId());
        ASSERT_EQ(original.getToCityId(), restored.getToCityId());
        ASSERT_NEAR(original.getPrice(), restored.getPrice(), 0.01);
    });
    
    // FlightManager 测试
    suite.addTest("FlightManager添加航班", []() {
        FlightManager manager;
        Flight flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00);
        
        ASSERT_TRUE(manager.addFlight(flight));
        ASSERT_TRUE(manager.exists("CA1501"));
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("FlightManager添加重复航班", []() {
        FlightManager manager;
        Flight flight1("CA1501", 1, 2, 7, 0, 9, 10, 1080.00);
        Flight flight2("CA1501", 2, 3, 8, 0, 10, 0, 1200.00);
        
        ASSERT_TRUE(manager.addFlight(flight1));
        ASSERT_FALSE(manager.addFlight(flight2));
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("FlightManager删除航班", []() {
        FlightManager manager;
        Flight flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00);
        manager.addFlight(flight);
        
        ASSERT_TRUE(manager.removeFlight("CA1501"));
        ASSERT_FALSE(manager.exists("CA1501"));
        ASSERT_EQ(0, manager.size());
    });
    
    suite.addTest("FlightManager按航班号查询", []() {
        FlightManager manager;
        Flight flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00);
        manager.addFlight(flight);
        
        auto found = manager.getFlightByNo("CA1501");
        ASSERT_TRUE(found.has_value());
        ASSERT_EQ("CA1501", found->getFlightNo());
        
        auto notFound = manager.getFlightByNo("MU9999");
        ASSERT_FALSE(notFound.has_value());
    });
    
    suite.addTest("FlightManager按出发城市查询", []() {
        FlightManager manager;
        manager.addFlight(Flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00));
        manager.addFlight(Flight("MU5101", 1, 3, 8, 0, 11, 0, 1500.00));
        manager.addFlight(Flight("CZ3101", 2, 3, 9, 0, 12, 0, 1200.00));
        
        auto flights = manager.getFlightsFromCity(1);
        ASSERT_EQ(2, flights.size());
    });
    
    suite.addTest("FlightManager删除城市相关航班", []() {
        FlightManager manager;
        manager.addFlight(Flight("CA1501", 1, 2, 7, 0, 9, 10, 1080.00));
        manager.addFlight(Flight("CA1502", 2, 1, 10, 0, 12, 10, 1080.00));
        manager.addFlight(Flight("CZ3101", 2, 3, 9, 0, 12, 0, 1200.00));
        
        manager.removeFlightsForCity(1);
        
        ASSERT_EQ(1, manager.size());
        ASSERT_TRUE(manager.exists("CZ3101"));
        ASSERT_FALSE(manager.exists("CA1501"));
        ASSERT_FALSE(manager.exists("CA1502"));
    });
    
    suite.run();
}
