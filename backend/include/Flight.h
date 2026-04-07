#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>
#include <iostream>

/**
 * 航班类 - 表示一趟航班的信息
 */
class Flight {
private:
    std::string flightNo;    // 航班号
    int fromCityId;          // 出发城市ID
    int toCityId;            // 到达城市ID
    int departHour;          // 出发小时
    int departMinute;        // 出发分钟
    int arriveHour;          // 到达小时
    int arriveMinute;        // 到达分钟
    double price;            // 票价

public:
    Flight();
    Flight(const std::string& flightNo, int fromCityId, int toCityId,
           int departHour, int departMinute, int arriveHour, int arriveMinute,
           double price);
    
    // Getters
    std::string getFlightNo() const;
    int getFromCityId() const;
    int getToCityId() const;
    int getDepartHour() const;
    int getDepartMinute() const;
    int getArriveHour() const;
    int getArriveMinute() const;
    double getPrice() const;
    
    // 获取格式化时间字符串
    std::string getDepartTimeStr() const;
    std::string getArriveTimeStr() const;
    
    // 获取出发时间（分钟表示，从0:00开始）
    int getDepartTimeMinutes() const;
    // 获取到达时间（分钟表示）
    int getArriveTimeMinutes() const;
    
    // 计算飞行时间（分钟），考虑跨天
    int getFlightTime() const;
    
    // 序列化
    std::string serialize() const;
    static Flight deserialize(const std::string& data);
    
    // 输出
    friend std::ostream& operator<<(std::ostream& os, const Flight& flight);
    
    // 比较
    bool operator==(const Flight& other) const;
};

#endif // FLIGHT_H
