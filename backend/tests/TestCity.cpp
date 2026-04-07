#include "TestFramework.h"
#include "../include/City.h"
#include "../include/CityManager.h"

/**
 * 城市模块测试
 */

void runCityTests() {
    TestSuite suite("城市模块测试");
    
    // City 类测试
    suite.addTest("City构造函数", []() {
        City city(1, "北京");
        ASSERT_EQ(1, city.getId());
        ASSERT_EQ("北京", city.getName());
    });
    
    suite.addTest("City默认构造函数", []() {
        City city;
        ASSERT_EQ(-1, city.getId());
        ASSERT_EQ("", city.getName());
    });
    
    suite.addTest("City序列化与反序列化", []() {
        City original(5, "上海");
        std::string serialized = original.serialize();
        City restored = City::deserialize(serialized);
        
        ASSERT_EQ(original.getId(), restored.getId());
        ASSERT_EQ(original.getName(), restored.getName());
    });
    
    suite.addTest("City相等性比较", []() {
        City city1(1, "北京");
        City city2(1, "北京");
        City city3(2, "上海");
        
        ASSERT_TRUE(city1 == city2);
        ASSERT_FALSE(city1 == city3);
    });
    
    // CityManager 测试
    suite.addTest("CityManager添加城市", []() {
        CityManager manager;
        int id = manager.addCity("北京");
        
        ASSERT_GT(id, 0);
        ASSERT_TRUE(manager.exists(id));
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("CityManager添加重复城市", []() {
        CityManager manager;
        manager.addCity("北京");
        int id2 = manager.addCity("北京");
        
        ASSERT_EQ(-1, id2);  // 重复添加应返回-1
        ASSERT_EQ(1, manager.size());
    });
    
    suite.addTest("CityManager删除城市", []() {
        CityManager manager;
        int id = manager.addCity("北京");
        
        ASSERT_TRUE(manager.removeCity(id));
        ASSERT_FALSE(manager.exists(id));
        ASSERT_EQ(0, manager.size());
    });
    
    suite.addTest("CityManager删除不存在的城市", []() {
        CityManager manager;
        ASSERT_FALSE(manager.removeCity(999));
    });
    
    suite.addTest("CityManager按ID查询", []() {
        CityManager manager;
        int id = manager.addCity("北京");
        
        auto city = manager.getCityById(id);
        ASSERT_TRUE(city.has_value());
        ASSERT_EQ("北京", city->getName());
    });
    
    suite.addTest("CityManager按名称查询", []() {
        CityManager manager;
        manager.addCity("北京");
        
        auto city = manager.getCityByName("北京");
        ASSERT_TRUE(city.has_value());
        ASSERT_EQ("北京", city->getName());
        
        auto notFound = manager.getCityByName("不存在");
        ASSERT_FALSE(notFound.has_value());
    });
    
    suite.addTest("CityManager获取所有城市", []() {
        CityManager manager;
        manager.addCity("北京");
        manager.addCity("上海");
        manager.addCity("广州");
        
        auto cities = manager.getAllCities();
        ASSERT_EQ(3, cities.size());
    });
    
    suite.addTest("CityManager清空", []() {
        CityManager manager;
        manager.addCity("北京");
        manager.addCity("上海");
        manager.clear();
        
        ASSERT_EQ(0, manager.size());
    });
    
    suite.run();
}
