#include "PathFinder.h"
#include "TimeUtils.h"
#include "Logger.h"
#include <queue>
#include <unordered_set>
#include <sstream>
#include <iomanip>
#include <limits>

bool PathFinder::DijkstraState::operator>(const DijkstraState& other) const {
    return totalTime > other.totalTime;
}

PathFinder::PathFinder(const CityManager& cityManager, const TrainManager& trainManager)
    : cityManager(cityManager), graph(&trainManager.getGraph()) {}

PathFinder::PathFinder(const CityManager& cityManager, const FlightManager& flightManager)
    : cityManager(cityManager), graph(&flightManager.getGraph()) {}

PathResult PathFinder::findFastestPath(int fromCityId, int toCityId, int startTime) {
    return findPath(fromCityId, toCityId, startTime, OptimizeStrategy::FASTEST);
}

PathResult PathFinder::findCheapestPath(int fromCityId, int toCityId, int startTime) {
    return findPath(fromCityId, toCityId, startTime, OptimizeStrategy::CHEAPEST);
}

PathResult PathFinder::findPath(int fromCityId, int toCityId, int startTime, OptimizeStrategy strategy) {
    PathResult result;
    
    std::string strategyStr = (strategy == OptimizeStrategy::FASTEST) ? "最快" : "最省钱";
    LOG_INFO("PathFinder", "开始查询路径: " + std::to_string(fromCityId) + " -> " + 
             std::to_string(toCityId) + " (" + strategyStr + ")");
    
    // 验证城市存在
    if (!cityManager.exists(fromCityId)) {
        result.errorMsg = "出发城市不存在";
        LOG_WARN("PathFinder", result.errorMsg);
        return result;
    }
    if (!cityManager.exists(toCityId)) {
        result.errorMsg = "目的城市不存在";
        LOG_WARN("PathFinder", result.errorMsg);
        return result;
    }
    if (fromCityId == toCityId) {
        result.errorMsg = "出发城市和目的城市相同";
        LOG_WARN("PathFinder", result.errorMsg);
        return result;
    }
    
    // 使用优先队列实现Dijkstra算法
    auto compare = [&strategy](const DijkstraState& a, const DijkstraState& b) {
        if (strategy == OptimizeStrategy::FASTEST) {
            return a.totalTime > b.totalTime;
        } else {
            return a.totalCost > b.totalCost;
        }
    };
    
    std::priority_queue<DijkstraState, std::vector<DijkstraState>, decltype(compare)> pq(compare);
    
    // 记录到达每个城市的最优状态
    std::unordered_map<long long, double> bestCost;
    std::unordered_map<long long, int> bestTime;
    
    // 初始状态
    DijkstraState initial;
    initial.cityId = fromCityId;
    initial.currentTime = startTime;
    initial.totalCost = 0;
    initial.totalTime = 0;
    
    pq.push(initial);
    
    int iterations = 0;
    const int MAX_ITERATIONS = 100000;
    
    while (!pq.empty() && iterations < MAX_ITERATIONS) {
        iterations++;
        
        DijkstraState current = pq.top();
        pq.pop();
        
        // 到达目的地
        if (current.cityId == toCityId) {
            result.found = true;
            result.path = current.path;
            result.totalTime = current.totalTime;
            result.totalCost = current.totalCost;
            
            LOG_INFO("PathFinder", "找到路径: 总时间=" + std::to_string(result.totalTime) + 
                     "分钟, 总费用=" + std::to_string(result.totalCost) + "元, 中转=" + 
                     std::to_string(result.path.size()) + "次");
            return result;
        }
        
        // 状态键（用于剪枝）
        long long stateKey = (long long)current.cityId * 10000 + (current.currentTime % TimeUtils::MINUTES_PER_DAY) / 10;
        
        // 剪枝
        if (strategy == OptimizeStrategy::FASTEST) {
            if (bestTime.count(stateKey) && bestTime[stateKey] < current.totalTime) {
                continue;
            }
            bestTime[stateKey] = current.totalTime;
        } else {
            if (bestCost.count(stateKey) && bestCost[stateKey] < current.totalCost) {
                continue;
            }
            bestCost[stateKey] = current.totalCost;
        }
        
        // 遍历所有从当前城市出发的边
        std::vector<Edge> edges = graph->getEdgesFrom(current.cityId);
        
        for (const Edge& edge : edges) {
            const Train& transport = edge.train;  // Train结构复用于存储航班信息
            
            // 计算等待时间
            int waitTime = TimeUtils::calculateWaitTime(
                current.currentTime % TimeUtils::MINUTES_PER_DAY,
                transport.getDepartTimeMinutes()
            );
            
            // 计算行程时间
            int travelTime = transport.getTravelTime();
            
            // 创建新状态
            DijkstraState next;
            next.cityId = edge.toCity;
            next.currentTime = current.currentTime + waitTime + travelTime;
            next.totalCost = current.totalCost + transport.getPrice();
            next.totalTime = current.totalTime + waitTime + travelTime;
            next.path = current.path;
            
            // 添加路径节点
            PathNode node;
            node.cityId = edge.toCity;
            node.train = transport;
            node.arriveTime = next.currentTime;
            node.waitTime = waitTime;
            node.totalCost = next.totalCost;
            node.totalTime = next.totalTime;
            next.path.push_back(node);
            
            // 检查是否值得探索
            long long nextStateKey = (long long)next.cityId * 10000 + (next.currentTime % TimeUtils::MINUTES_PER_DAY) / 10;
            
            bool shouldExplore = false;
            if (strategy == OptimizeStrategy::FASTEST) {
                if (!bestTime.count(nextStateKey) || bestTime[nextStateKey] > next.totalTime) {
                    shouldExplore = true;
                }
            } else {
                if (!bestCost.count(nextStateKey) || bestCost[nextStateKey] > next.totalCost) {
                    shouldExplore = true;
                }
            }
            
            if (shouldExplore) {
                pq.push(next);
            }
        }
    }
    
    result.errorMsg = "未找到从出发城市到目的城市的路径";
    LOG_WARN("PathFinder", result.errorMsg);
    return result;
}

std::string PathFinder::formatPathResult(const PathResult& result, TransportType type) const {
    std::ostringstream oss;
    
    if (!result.found) {
        oss << "查询失败: " << result.errorMsg << std::endl;
        return oss.str();
    }
    
    std::string transportName = TransportTypeUtils::toString(type);
    std::string vehicleName = (type == TransportType::TRAIN) ? "列车" : "航班";
    std::string numberName = (type == TransportType::TRAIN) ? "车次" : "航班号";
    
    oss << "\n";
    oss << "╔══════════════════════════════════════════════════════════════╗\n";
    oss << "║                      最优路径查询结果                        ║\n";
    oss << "║                    交通工具: " << std::left << std::setw(31) << transportName << "║\n";
    oss << "╠══════════════════════════════════════════════════════════════╣\n";
    
    oss << "║ 总耗时: " << std::left << std::setw(52) 
        << TimeUtils::formatDuration(result.totalTime) << "║\n";
    oss << "║ 总费用: ￥" << std::left << std::setw(50) 
        << std::fixed << std::setprecision(2) << result.totalCost << "║\n";
    
    oss << "╠══════════════════════════════════════════════════════════════╣\n";
    oss << "║                        详细行程                              ║\n";
    oss << "╠══════════════════════════════════════════════════════════════╣\n";
    
    int step = 1;
    for (const PathNode& node : result.path) {
        auto fromCity = cityManager.getCityById(node.train.getFromCityId());
        auto toCity = cityManager.getCityById(node.train.getToCityId());
        
        std::string fromName = fromCity ? fromCity->getName() : "未知";
        std::string toName = toCity ? toCity->getName() : "未知";
        
        oss << "║ 第" << step << "程:                                                       ║\n";
        
        if (node.waitTime > 0) {
            std::ostringstream waitStr;
            waitStr << "  等待 " << TimeUtils::formatDuration(node.waitTime);
            oss << "║ " << std::left << std::setw(60) << waitStr.str() << "║\n";
        }
        
        std::ostringstream transportStr;
        transportStr << "  乘坐 " << node.train.getTrainNo() << " " << vehicleName;
        oss << "║ " << std::left << std::setw(60) << transportStr.str() << "║\n";
        
        std::ostringstream routeStr;
        routeStr << "  " << fromName << " (" << node.train.getDepartTimeStr() << ") -> "
                 << toName << " (" << node.train.getArriveTimeStr() << ")";
        oss << "║ " << std::left << std::setw(60) << routeStr.str() << "║\n";
        
        std::ostringstream priceStr;
        priceStr << "  票价: ￥" << std::fixed << std::setprecision(2) << node.train.getPrice()
                 << "  行程: " << TimeUtils::formatDuration(node.train.getTravelTime());
        oss << "║ " << std::left << std::setw(60) << priceStr.str() << "║\n";
        
        if (step < (int)result.path.size()) {
            oss << "║                                                              ║\n";
        }
        
        step++;
    }
    
    oss << "╚══════════════════════════════════════════════════════════════╝\n";
    
    return oss.str();
}
