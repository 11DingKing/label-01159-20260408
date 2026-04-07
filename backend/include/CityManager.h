#ifndef CITY_MANAGER_H
#define CITY_MANAGER_H

#include <vector>
#include <unordered_map>
#include <string>
#include <optional>
#include "City.h"

/**
 * 城市管理类 - 管理所有城市信息
 */
class CityManager {
private:
    std::unordered_map<int, City> cities;        // ID -> City
    std::unordered_map<std::string, int> nameIndex;  // Name -> ID
    int nextId;                                   // 下一个可用ID
    
public:
    CityManager();
    
    // 添加城市，返回城市ID
    int addCity(const std::string& name);
    
    // 删除城市，返回是否成功
    bool removeCity(int id);
    
    // 根据ID获取城市
    std::optional<City> getCityById(int id) const;
    
    // 根据名称获取城市
    std::optional<City> getCityByName(const std::string& name) const;
    
    // 获取所有城市
    std::vector<City> getAllCities() const;
    
    // 检查城市是否存在
    bool exists(int id) const;
    bool existsByName(const std::string& name) const;
    
    // 获取城市数量
    size_t size() const;
    
    // 清空所有城市
    void clear();
    
    // 加载预置数据
    void loadFromFile(const std::string& filename);
    
    // 保存数据
    void saveToFile(const std::string& filename) const;
};

#endif // CITY_MANAGER_H
