#ifndef TIME_UTILS_H
#define TIME_UTILS_H

#include <string>

/**
 * 时间工具类 - 处理时间相关的计算
 */
class TimeUtils {
public:
    // 将小时和分钟转换为从0:00开始的分钟数
    static int toMinutes(int hour, int minute);
    
    // 将分钟数转换为格式化字符串 HH:MM
    static std::string formatTime(int totalMinutes);
    
    // 计算等待时间（分钟）
    // currentTime: 当前时间（分钟）
    // departTime: 列车出发时间（分钟）
    // 如果出发时间早于当前时间，视为次日发车
    static int calculateWaitTime(int currentTime, int departTime);
    
    // 计算行程时间（分钟）
    // departTime: 出发时间（分钟）
    // arriveTime: 到达时间（分钟）
    // 如果到达时间早于出发时间，视为跨天
    static int calculateTravelTime(int departTime, int arriveTime);
    
    // 解析时间字符串 "HH:MM" 为分钟数
    static int parseTime(const std::string& timeStr);
    
    // 格式化时间为天数+小时+分钟的可读格式
    static std::string formatDuration(int totalMinutes);
    
    // 常量
    static const int MINUTES_PER_DAY = 24 * 60;
};

#endif // TIME_UTILS_H
