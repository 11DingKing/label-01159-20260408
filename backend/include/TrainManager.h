#ifndef TRAIN_MANAGER_H
#define TRAIN_MANAGER_H

#include <vector>
#include <unordered_map>
#include <string>
#include <optional>
#include "Train.h"
#include "Graph.h"

/**
 * 列车管理类 - 管理所有列车时刻表
 */
class TrainManager {
private:
    std::unordered_map<std::string, Train> trains;  // 车次号 -> Train
    Graph graph;                                     // 交通网络图
    
public:
    TrainManager();
    
    // 添加列车，返回是否成功
    bool addTrain(const Train& train);
    
    // 删除列车，返回是否成功
    bool removeTrain(const std::string& trainNo);
    
    // 删除与某城市相关的所有列车
    void removeTrainsForCity(int cityId);
    
    // 根据车次号获取列车
    std::optional<Train> getTrainByNo(const std::string& trainNo) const;
    
    // 获取从某城市出发的所有列车
    std::vector<Train> getTrainsFromCity(int cityId) const;
    
    // 获取到达某城市的所有列车
    std::vector<Train> getTrainsToCity(int cityId) const;
    
    // 获取所有列车
    std::vector<Train> getAllTrains() const;
    
    // 检查列车是否存在
    bool exists(const std::string& trainNo) const;
    
    // 获取列车数量
    size_t size() const;
    
    // 获取图引用（用于路径查询）
    const Graph& getGraph() const;
    
    // 清空所有列车
    void clear();
    
    // 加载预置数据
    void loadFromFile(const std::string& filename);
    
    // 保存数据
    void saveToFile(const std::string& filename) const;
};

#endif // TRAIN_MANAGER_H
