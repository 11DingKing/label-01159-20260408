#include "FlightManager.h"
#include "Logger.h"
#include <fstream>
#include <iostream>
#include <algorithm>

FlightManager::FlightManager() {}

bool FlightManager::addFlight(const Flight& flight) {
    if (exists(flight.getFlightNo())) {
        LOG_WARN("FlightManager", "添加航班失败: 航班号 " + flight.getFlightNo() + " 已存在");
        return false;
    }
    
    flights[flight.getFlightNo()] = flight;
    
    // 创建一个临时Train对象用于图的边（复用Graph结构）
    Train trainEdge(flight.getFlightNo(), flight.getFromCityId(), flight.getToCityId(),
                    flight.getDepartHour(), flight.getDepartMinute(),
                    flight.getArriveHour(), flight.getArriveMinute(),
                    flight.getPrice());
    graph.addEdge(trainEdge);
    
    LOG_INFO("FlightManager", "添加航班: " + flight.getFlightNo() + " (" + 
             std::to_string(flight.getFromCityId()) + " -> " + 
             std::to_string(flight.getToCityId()) + ")");
    
    return true;
}

bool FlightManager::removeFlight(const std::string& flightNo) {
    auto it = flights.find(flightNo);
    if (it == flights.end()) {
        LOG_WARN("FlightManager", "删除航班失败: 航班号 " + flightNo + " 不存在");
        return false;
    }
    
    LOG_INFO("FlightManager", "删除航班: " + flightNo);
    
    graph.removeEdge(flightNo);
    flights.erase(it);
    
    return true;
}

void FlightManager::removeFlightsForCity(int cityId) {
    std::vector<std::string> toRemove;
    
    for (const auto& pair : flights) {
        if (pair.second.getFromCityId() == cityId || 
            pair.second.getToCityId() == cityId) {
            toRemove.push_back(pair.first);
        }
    }
    
    for (const auto& flightNo : toRemove) {
        LOG_INFO("FlightManager", "删除航班(关联城市删除): " + flightNo);
        flights.erase(flightNo);
    }
    
    graph.removeEdgesForCity(cityId);
}

std::optional<Flight> FlightManager::getFlightByNo(const std::string& flightNo) const {
    auto it = flights.find(flightNo);
    if (it != flights.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<Flight> FlightManager::getFlightsFromCity(int cityId) const {
    std::vector<Flight> result;
    
    for (const auto& pair : flights) {
        if (pair.second.getFromCityId() == cityId) {
            result.push_back(pair.second);
        }
    }
    
    std::sort(result.begin(), result.end(),
        [](const Flight& a, const Flight& b) {
            return a.getDepartTimeMinutes() < b.getDepartTimeMinutes();
        });
    
    return result;
}

std::vector<Flight> FlightManager::getFlightsToCity(int cityId) const {
    std::vector<Flight> result;
    
    for (const auto& pair : flights) {
        if (pair.second.getToCityId() == cityId) {
            result.push_back(pair.second);
        }
    }
    
    return result;
}

std::vector<Flight> FlightManager::getAllFlights() const {
    std::vector<Flight> result;
    result.reserve(flights.size());
    
    for (const auto& pair : flights) {
        result.push_back(pair.second);
    }
    
    std::sort(result.begin(), result.end(),
        [](const Flight& a, const Flight& b) {
            return a.getFlightNo() < b.getFlightNo();
        });
    
    return result;
}

bool FlightManager::exists(const std::string& flightNo) const {
    return flights.find(flightNo) != flights.end();
}

size_t FlightManager::size() const {
    return flights.size();
}

const Graph& FlightManager::getGraph() const {
    return graph;
}

void FlightManager::clear() {
    flights.clear();
    graph.clear();
}

void FlightManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        LOG_WARN("FlightManager", "无法打开航班数据文件: " + filename);
        return;
    }
    
    std::string line;
    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        
        try {
            Flight flight = Flight::deserialize(line);
            flights[flight.getFlightNo()] = flight;
            
            Train trainEdge(flight.getFlightNo(), flight.getFromCityId(), flight.getToCityId(),
                            flight.getDepartHour(), flight.getDepartMinute(),
                            flight.getArriveHour(), flight.getArriveMinute(),
                            flight.getPrice());
            graph.addEdge(trainEdge);
        } catch (const std::exception& e) {
            LOG_ERROR("FlightManager", "解析航班数据失败: " + line);
        }
    }
    
    LOG_INFO("FlightManager", "从文件加载了 " + std::to_string(flights.size()) + " 个航班");
}

void FlightManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        LOG_ERROR("FlightManager", "无法保存航班数据到文件: " + filename);
        return;
    }
    
    file << "# 航班时刻表数据文件" << std::endl;
    file << "# 格式: 航班号,出发城市ID,到达城市ID,出发时,出发分,到达时,到达分,票价" << std::endl;
    
    for (const auto& flight : getAllFlights()) {
        file << flight.serialize() << std::endl;
    }
    
    LOG_INFO("FlightManager", "保存了 " + std::to_string(flights.size()) + " 个航班到文件");
}
