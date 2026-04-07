#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <unordered_map>
#include <string>
#include "Train.h"

/**
 * 边结构 - 表示图中的一条边（一趟列车）
 */
struct Edge {
    int toCity;          // 目标城市ID
    Train train;         // 列车信息
    
    Edge(int toCity, const Train& train) : toCity(toCity), train(train) {}
};

/**
 * 路径节点 - 用于记录最短路径中的一个节点
 */
struct PathNode {
    int cityId;          // 城市ID
    Train train;         // 乘坐的列车（到达该城市的列车）
    int arriveTime;      // 到达时间（分钟，可能超过24*60表示次日）
    int waitTime;        // 等待时间（分钟）
    double totalCost;    // 累计费用
    int totalTime;       // 累计时间（分钟）
    
    PathNode() : cityId(-1), arriveTime(0), waitTime(0), totalCost(0), totalTime(0) {}
};

/**
 * 图类 - 使用邻接表存储交通网络
 */
class Graph {
private:
    // 邻接表：城市ID -> 从该城市出发的所有边
    std::unordered_map<int, std::vector<Edge>> adjacencyList;
    
public:
    Graph();
    
    // 添加边（添加一趟列车）
    void addEdge(const Train& train);
    
    // 删除边（删除一趟列车）
    void removeEdge(const std::string& trainNo);
    
    // 删除与某城市相关的所有边
    void removeEdgesForCity(int cityId);
    
    // 获取从某城市出发的所有边
    std::vector<Edge> getEdgesFrom(int cityId) const;
    
    // 获取所有边
    std::vector<Edge> getAllEdges() const;
    
    // 清空图
    void clear();
    
    // 检查是否存在从from到to的直达列车
    bool hasDirectTrain(int fromCity, int toCity) const;
};

#endif // GRAPH_H
