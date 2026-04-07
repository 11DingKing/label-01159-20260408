#include "Graph.h"
#include <algorithm>

Graph::Graph() {}

void Graph::addEdge(const Train& train) {
    int fromCity = train.getFromCityId();
    adjacencyList[fromCity].emplace_back(train.getToCityId(), train);
}

void Graph::removeEdge(const std::string& trainNo) {
    for (auto& pair : adjacencyList) {
        auto& edges = pair.second;
        edges.erase(
            std::remove_if(edges.begin(), edges.end(),
                [&trainNo](const Edge& edge) {
                    return edge.train.getTrainNo() == trainNo;
                }),
            edges.end()
        );
    }
}

void Graph::removeEdgesForCity(int cityId) {
    // 删除从该城市出发的所有边
    adjacencyList.erase(cityId);
    
    // 删除到达该城市的所有边
    for (auto& pair : adjacencyList) {
        auto& edges = pair.second;
        edges.erase(
            std::remove_if(edges.begin(), edges.end(),
                [cityId](const Edge& edge) {
                    return edge.toCity == cityId;
                }),
            edges.end()
        );
    }
}

std::vector<Edge> Graph::getEdgesFrom(int cityId) const {
    auto it = adjacencyList.find(cityId);
    if (it != adjacencyList.end()) {
        return it->second;
    }
    return {};
}

std::vector<Edge> Graph::getAllEdges() const {
    std::vector<Edge> allEdges;
    for (const auto& pair : adjacencyList) {
        for (const auto& edge : pair.second) {
            allEdges.push_back(edge);
        }
    }
    return allEdges;
}

void Graph::clear() {
    adjacencyList.clear();
}

bool Graph::hasDirectTrain(int fromCity, int toCity) const {
    auto edges = getEdgesFrom(fromCity);
    for (const auto& edge : edges) {
        if (edge.toCity == toCity) {
            return true;
        }
    }
    return false;
}
