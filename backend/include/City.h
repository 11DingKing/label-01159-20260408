#ifndef CITY_H
#define CITY_H

#include <string>
#include <iostream>

/**
 * 城市类 - 表示交通网络中的一个节点
 */
class City {
private:
    int id;              // 城市唯一标识
    std::string name;    // 城市名称

public:
    City();
    City(int id, const std::string& name);
    
    // Getters
    int getId() const;
    std::string getName() const;
    
    // Setters
    void setId(int id);
    void setName(const std::string& name);
    
    // 序列化
    std::string serialize() const;
    static City deserialize(const std::string& data);
    
    // 输出
    friend std::ostream& operator<<(std::ostream& os, const City& city);
    
    // 比较
    bool operator==(const City& other) const;
};

#endif // CITY_H
