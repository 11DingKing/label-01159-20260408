#include "CityManager.h"
#include "Logger.h"
#include <fstream>
#include <iostream>
#include <algorithm>

CityManager::CityManager() : nextId(1) {}

int CityManager::addCity(const std::string& name) {
    // 检查是否已存在同名城市
    if (existsByName(name)) {
        LOG_WARN("CityManager", "添加城市失败: 城市 '" + name + "' 已存在");
        return -1;
    }
    
    City city(nextId, name);
    cities[nextId] = city;
    nameIndex[name] = nextId;
    
    LOG_INFO("CityManager", "添加城市: [" + std::to_string(nextId) + "] " + name);
    
    return nextId++;
}

bool CityManager::removeCity(int id) {
    auto it = cities.find(id);
    if (it == cities.end()) {
        LOG_WARN("CityManager", "删除城市失败: ID " + std::to_string(id) + " 不存在");
        return false;
    }
    
    std::string name = it->second.getName();
    
    LOG_INFO("CityManager", "删除城市: [" + std::to_string(id) + "] " + name);
    
    nameIndex.erase(name);
    cities.erase(it);
    
    return true;
}

std::optional<City> CityManager::getCityById(int id) const {
    auto it = cities.find(id);
    if (it != cities.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::optional<City> CityManager::getCityByName(const std::string& name) const {
    auto it = nameIndex.find(name);
    if (it != nameIndex.end()) {
        return getCityById(it->second);
    }
    return std::nullopt;
}

std::vector<City> CityManager::getAllCities() const {
    std::vector<City> result;
    result.reserve(cities.size());
    
    for (const auto& pair : cities) {
        result.push_back(pair.second);
    }
    
    // 按ID排序
    std::sort(result.begin(), result.end(),
        [](const City& a, const City& b) {
            return a.getId() < b.getId();
        });
    
    return result;
}

bool CityManager::exists(int id) const {
    return cities.find(id) != cities.end();
}

bool CityManager::existsByName(const std::string& name) const {
    return nameIndex.find(name) != nameIndex.end();
}

size_t CityManager::size() const {
    return cities.size();
}

void CityManager::clear() {
    cities.clear();
    nameIndex.clear();
    nextId = 1;
}

void CityManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        LOG_WARN("CityManager", "无法打开城市数据文件: " + filename);
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        try {
            City city = City::deserialize(line);
            cities[city.getId()] = city;
            nameIndex[city.getName()] = city.getId();
            
            if (city.getId() >= nextId) {
                nextId = city.getId() + 1;
            }
        } catch (const std::exception& e) {
            LOG_ERROR("CityManager", "解析城市数据失败: " + line);
        }
    }
    
    LOG_INFO("CityManager", "从文件加载了 " + std::to_string(cities.size()) + " 个城市");
}

void CityManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("CityManager", "无法保存城市数据到文件: " + filename);
        return;
    }
    
    file << "# 城市数据文件" << std::endl;
    file << "# 格式: ID,名称" << std::endl;
    
    for (const auto& city : getAllCities()) {
        file << city.serialize() << std::endl;
    }
    
    LOG_INFO("CityManager", "保存了 " + std::to_string(cities.size()) + " 个城市到文件");
}
