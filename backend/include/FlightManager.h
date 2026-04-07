#ifndef FLIGHT_MANAGER_H
#define FLIGHT_MANAGER_H

#include <vector>
#include <unordered_map>
#include <string>
#include <optional>
#include "Flight.h"
#include "Graph.h"

/**
 * 航班管理类 - 管理所有航班时刻表
 */
class FlightManager {
private:
    std::unordered_map<std::string, Flight> flights;  // 航班号 -> Flight
    Graph graph;                                       // 航空网络图
    
public:
    FlightManager();
    
    // 添加航班，返回是否成功
    bool addFlight(const Flight& flight);
    
    // 删除航班，返回是否成功
    bool removeFlight(const std::string& flightNo);
    
    // 删除与某城市相关的所有航班
    void removeFlightsForCity(int cityId);
    
    // 根据航班号获取航班
    std::optional<Flight> getFlightByNo(const std::string& flightNo) const;
    
    // 获取从某城市出发的所有航班
    std::vector<Flight> getFlightsFromCity(int cityId) const;
    
    // 获取到达某城市的所有航班
    std::vector<Flight> getFlightsToCity(int cityId) const;
    
    // 获取所有航班
    std::vector<Flight> getAllFlights() const;
    
    // 检查航班是否存在
    bool exists(const std::string& flightNo) const;
    
    // 获取航班数量
    size_t size() const;
    
    // 获取图引用（用于路径查询）
    const Graph& getGraph() const;
    
    // 清空所有航班
    void clear();
    
    // 加载预置数据
    void loadFromFile(const std::string& filename);
    
    // 保存数据
    void saveToFile(const std::string& filename) const;
};

#endif // FLIGHT_MANAGER_H
