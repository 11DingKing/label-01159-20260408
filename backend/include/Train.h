#ifndef TRAIN_H
#define TRAIN_H

#include <string>
#include <iostream>

/**
 * 列车类 - 表示一趟列车的信息
 */
class Train {
private:
    std::string trainNo;     // 车次号
    int fromCityId;          // 出发城市ID
    int toCityId;            // 到达城市ID
    int departHour;          // 出发小时
    int departMinute;        // 出发分钟
    int arriveHour;          // 到达小时
    int arriveMinute;        // 到达分钟
    double price;            // 票价

public:
    Train();
    Train(const std::string& trainNo, int fromCityId, int toCityId,
          int departHour, int departMinute, int arriveHour, int arriveMinute,
          double price);
    
    // Getters
    std::string getTrainNo() const;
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
    
    // 计算行程时间（分钟），考虑跨天
    int getTravelTime() const;
    
    // 序列化
    std::string serialize() const;
    static Train deserialize(const std::string& data);
    
    // 输出
    friend std::ostream& operator<<(std::ostream& os, const Train& train);
    
    // 比较
    bool operator==(const Train& other) const;
};

#endif // TRAIN_H
