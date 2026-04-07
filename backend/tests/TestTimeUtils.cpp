#include "TestFramework.h"
#include "../include/TimeUtils.h"
#include <stdexcept>

/**
 * 时间工具测试
 */

void runTimeUtilsTests() {
    TestSuite suite("时间工具测试");
    
    suite.addTest("toMinutes转换", []() {
        ASSERT_EQ(0, TimeUtils::toMinutes(0, 0));
        ASSERT_EQ(60, TimeUtils::toMinutes(1, 0));
        ASSERT_EQ(90, TimeUtils::toMinutes(1, 30));
        ASSERT_EQ(1439, TimeUtils::toMinutes(23, 59));
    });
    
    suite.addTest("formatTime格式化", []() {
        ASSERT_EQ("00:00", TimeUtils::formatTime(0));
        ASSERT_EQ("01:30", TimeUtils::formatTime(90));
        ASSERT_EQ("12:00", TimeUtils::formatTime(720));
        ASSERT_EQ("23:59", TimeUtils::formatTime(1439));
    });
    
    suite.addTest("formatTime处理超过24小时", []() {
        ASSERT_EQ("00:00", TimeUtils::formatTime(1440));  // 24小时 = 0:00
        ASSERT_EQ("02:00", TimeUtils::formatTime(1560));  // 26小时 = 2:00
    });
    
    suite.addTest("calculateWaitTime同日等待", []() {
        // 当前8:00，列车10:00发车，等待2小时
        ASSERT_EQ(120, TimeUtils::calculateWaitTime(480, 600));
        
        // 当前10:00，列车10:00发车，等待0分钟
        ASSERT_EQ(0, TimeUtils::calculateWaitTime(600, 600));
    });
    
    suite.addTest("calculateWaitTime跨日等待", []() {
        // 当前22:00，列车6:00发车（次日），等待8小时
        ASSERT_EQ(480, TimeUtils::calculateWaitTime(1320, 360));
        
        // 当前23:00，列车1:00发车（次日），等待2小时
        ASSERT_EQ(120, TimeUtils::calculateWaitTime(1380, 60));
    });
    
    suite.addTest("calculateTravelTime同日行程", []() {
        // 8:00出发，12:00到达，行程4小时
        ASSERT_EQ(240, TimeUtils::calculateTravelTime(480, 720));
    });
    
    suite.addTest("calculateTravelTime跨日行程", []() {
        // 22:00出发，6:00到达（次日），行程8小时
        ASSERT_EQ(480, TimeUtils::calculateTravelTime(1320, 360));
    });
    
    suite.addTest("parseTime解析正确格式", []() {
        ASSERT_EQ(0, TimeUtils::parseTime("00:00"));
        ASSERT_EQ(90, TimeUtils::parseTime("01:30"));
        ASSERT_EQ(720, TimeUtils::parseTime("12:00"));
        ASSERT_EQ(1439, TimeUtils::parseTime("23:59"));
    });
    
    suite.addTest("parseTime解析错误格式", []() {
        ASSERT_THROWS(TimeUtils::parseTime("invalid"), std::invalid_argument);
        ASSERT_THROWS(TimeUtils::parseTime("25:00"), std::invalid_argument);
        ASSERT_THROWS(TimeUtils::parseTime("12:60"), std::invalid_argument);
        ASSERT_THROWS(TimeUtils::parseTime("12-30"), std::invalid_argument);
    });
    
    suite.addTest("formatDuration格式化时长", []() {
        ASSERT_EQ("0分钟", TimeUtils::formatDuration(0));
        ASSERT_EQ("30分钟", TimeUtils::formatDuration(30));
        ASSERT_EQ("1小时0分钟", TimeUtils::formatDuration(60));
        ASSERT_EQ("2小时30分钟", TimeUtils::formatDuration(150));
        ASSERT_EQ("1天0小时0分钟", TimeUtils::formatDuration(1440));
        ASSERT_EQ("1天2小时30分钟", TimeUtils::formatDuration(1590));
    });
    
    suite.run();
}
