#ifndef PATH_FINDER_H
#define PATH_FINDER_H

#include <vector>
#include <string>
#include <optional>
#include "Graph.h"
#include "CityManager.h"
#include "TrainManager.h"
#include "FlightManager.h"
#include "TransportType.h"

/**
 * 路径结果 - 包含完整的路径信息
 */
struct PathResult {
    bool found;                      // 是否找到路径
    std::vector<PathNode> path;      // 路径节点列表
    int totalTime;                   // 总时间（分钟）
    double totalCost;                // 总费用
    std::string errorMsg;            // 错误信息
    
    PathResult() : found(false), totalTime(0), totalCost(0) {}
};

/**
 * 优化策略枚举
 */
enum class OptimizeStrategy {
    FASTEST,    // 最快到达
    CHEAPEST    // 最省钱
};

/**
 * 路径查询类 - 实现最短路径算法
 * 支持火车和飞机两种交通工具
 */
class PathFinder {
private:
    const CityManager& cityManager;
    const Graph* graph;  // 指向当前使用的图（火车或飞机）
    
    // Dijkstra算法内部状态
    struct DijkstraState {
        int cityId;
        int currentTime;      // 当前时间（分钟，可能超过1440）
        double totalCost;     // 累计费用
        int totalTime;        // 累计时间（分钟）
        std::vector<PathNode> path;  // 到达该状态的路径
        
        // 用于优先队列比较
        bool operator>(const DijkstraState& other) const;
    };
    
public:
    // 使用火车网络
    PathFinder(const CityManager& cityManager, const TrainManager& trainManager);
    
    // 使用航班网络
    PathFinder(const CityManager& cityManager, const FlightManager& flightManager);
    
    // 查找最快路径
    // startTime: 出发时间（分钟，从0:00开始）
    PathResult findFastestPath(int fromCityId, int toCityId, int startTime);
    
    // 查找最省钱路径
    PathResult findCheapestPath(int fromCityId, int toCityId, int startTime);
    
    // 通用查找方法
    PathResult findPath(int fromCityId, int toCityId, int startTime, OptimizeStrategy strategy);
    
    // 格式化输出路径
    std::string formatPathResult(const PathResult& result, TransportType type = TransportType::TRAIN) const;
};

#endif // PATH_FINDER_H
