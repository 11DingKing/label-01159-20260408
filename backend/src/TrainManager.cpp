#include "TrainManager.h"
#include "Logger.h"
#include <fstream>
#include <iostream>
#include <algorithm>

TrainManager::TrainManager() {}

bool TrainManager::addTrain(const Train& train) {
    // 检查是否已存在同车次
    if (exists(train.getTrainNo())) {
        LOG_WARN("TrainManager", "添加列车失败: 车次 " + train.getTrainNo() + " 已存在");
        return false;
    }
    
    trains[train.getTrainNo()] = train;
    graph.addEdge(train);
    
    LOG_INFO("TrainManager", "添加列车: " + train.getTrainNo() + " (" + 
             std::to_string(train.getFromCityId()) + " -> " + 
             std::to_string(train.getToCityId()) + ")");
    
    return true;
}

bool TrainManager::removeTrain(const std::string& trainNo) {
    auto it = trains.find(trainNo);
    if (it == trains.end()) {
        LOG_WARN("TrainManager", "删除列车失败: 车次 " + trainNo + " 不存在");
        return false;
    }
    
    LOG_INFO("TrainManager", "删除列车: " + trainNo);
    
    graph.removeEdge(trainNo);
    trains.erase(it);
    
    return true;
}

void TrainManager::removeTrainsForCity(int cityId) {
    std::vector<std::string> toRemove;
    
    for (const auto& pair : trains) {
        if (pair.second.getFromCityId() == cityId || 
            pair.second.getToCityId() == cityId) {
            toRemove.push_back(pair.first);
        }
    }
    
    for (const auto& trainNo : toRemove) {
        LOG_INFO("TrainManager", "删除列车(关联城市删除): " + trainNo);
        trains.erase(trainNo);
    }
    
    graph.removeEdgesForCity(cityId);
}

std::optional<Train> TrainManager::getTrainByNo(const std::string& trainNo) const {
    auto it = trains.find(trainNo);
    if (it != trains.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<Train> TrainManager::getTrainsFromCity(int cityId) const {
    std::vector<Train> result;
    
    for (const auto& pair : trains) {
        if (pair.second.getFromCityId() == cityId) {
            result.push_back(pair.second);
        }
    }
    
    // 按出发时间排序
    std::sort(result.begin(), result.end(),
        [](const Train& a, const Train& b) {
            return a.getDepartTimeMinutes() < b.getDepartTimeMinutes();
        });
    
    return result;
}

std::vector<Train> TrainManager::getTrainsToCity(int cityId) const {
    std::vector<Train> result;
    
    for (const auto& pair : trains) {
        if (pair.second.getToCityId() == cityId) {
            result.push_back(pair.second);
        }
    }
    
    return result;
}

std::vector<Train> TrainManager::getAllTrains() const {
    std::vector<Train> result;
    result.reserve(trains.size());
    
    for (const auto& pair : trains) {
        result.push_back(pair.second);
    }
    
    // 按车次号排序
    std::sort(result.begin(), result.end(),
        [](const Train& a, const Train& b) {
            return a.getTrainNo() < b.getTrainNo();
        });
    
    return result;
}

bool TrainManager::exists(const std::string& trainNo) const {
    return trains.find(trainNo) != trains.end();
}

size_t TrainManager::size() const {
    return trains.size();
}

const Graph& TrainManager::getGraph() const {
    return graph;
}

void TrainManager::clear() {
    trains.clear();
    graph.clear();
}

void TrainManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        LOG_WARN("TrainManager", "无法打开列车数据文件: " + filename);
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        try {
            Train train = Train::deserialize(line);
            trains[train.getTrainNo()] = train;
            graph.addEdge(train);
        } catch (const std::exception& e) {
            LOG_ERROR("TrainManager", "解析列车数据失败: " + line);
        }
    }
    
    LOG_INFO("TrainManager", "从文件加载了 " + std::to_string(trains.size()) + " 趟列车");
}

void TrainManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("TrainManager", "无法保存列车数据到文件: " + filename);
        return;
    }
    
    file << "# 列车时刻表数据文件" << std::endl;
    file << "# 格式: 车次,出发城市ID,到达城市ID,出发时,出发分,到达时,到达分,票价" << std::endl;
    
    for (const auto& train : getAllTrains()) {
        file << train.serialize() << std::endl;
    }
    
    LOG_INFO("TrainManager", "保存了 " + std::to_string(trains.size()) + " 趟列车到文件");
}
