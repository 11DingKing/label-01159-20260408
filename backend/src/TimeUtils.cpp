#include "TimeUtils.h"
#include <sstream>
#include <iomanip>
#include <stdexcept>

int TimeUtils::toMinutes(int hour, int minute) {
    return hour * 60 + minute;
}

std::string TimeUtils::formatTime(int totalMinutes) {
    // 处理负数和超过一天的情况
    totalMinutes = ((totalMinutes % MINUTES_PER_DAY) + MINUTES_PER_DAY) % MINUTES_PER_DAY;
    
    int hours = totalMinutes / 60;
    int minutes = totalMinutes % 60;
    
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << hours << ":"
        << std::setfill('0') << std::setw(2) << minutes;
    return oss.str();
}

int TimeUtils::calculateWaitTime(int currentTime, int departTime) {
    // 将时间归一化到一天内
    currentTime = currentTime % MINUTES_PER_DAY;
    departTime = departTime % MINUTES_PER_DAY;
    
    if (departTime >= currentTime) {
        return departTime - currentTime;
    } else {
        // 次日发车
        return MINUTES_PER_DAY - currentTime + departTime;
    }
}

int TimeUtils::calculateTravelTime(int departTime, int arriveTime) {
    // 将时间归一化到一天内
    departTime = departTime % MINUTES_PER_DAY;
    arriveTime = arriveTime % MINUTES_PER_DAY;
    
    if (arriveTime >= departTime) {
        return arriveTime - departTime;
    } else {
        // 跨天到达
        return MINUTES_PER_DAY - departTime + arriveTime;
    }
}

int TimeUtils::parseTime(const std::string& timeStr) {
    std::istringstream iss(timeStr);
    int hour, minute;
    char colon;
    
    if (!(iss >> hour >> colon >> minute) || colon != ':') {
        throw std::invalid_argument("Invalid time format. Expected HH:MM");
    }
    
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        throw std::invalid_argument("Invalid time value");
    }
    
    return toMinutes(hour, minute);
}

std::string TimeUtils::formatDuration(int totalMinutes) {
    if (totalMinutes < 0) {
        return "无效时间";
    }
    
    int days = totalMinutes / MINUTES_PER_DAY;
    int remainingMinutes = totalMinutes % MINUTES_PER_DAY;
    int hours = remainingMinutes / 60;
    int minutes = remainingMinutes % 60;
    
    std::ostringstream oss;
    
    if (days > 0) {
        oss << days << "天";
    }
    if (hours > 0 || days > 0) {
        oss << hours << "小时";
    }
    oss << minutes << "分钟";
    
    return oss.str();
}
