#include "TestFramework.h"
#include "../include/Graph.h"
#include "../include/Train.h"

/**
 * 图结构测试
 */

void runGraphTests() {
    TestSuite suite("图结构测试");
    
    suite.addTest("Graph添加边", []() {
        Graph graph;
        Train train("G101", 1, 2, 8, 0, 12, 0, 500.00);
        
        graph.addEdge(train);
        
        auto edges = graph.getEdgesFrom(1);
        ASSERT_EQ(1, edges.size());
        ASSERT_EQ(2, edges[0].toCity);
        ASSERT_EQ("G101", edges[0].train.getTrainNo());
    });
    
    suite.addTest("Graph多条边", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        graph.addEdge(Train("G102", 1, 3, 9, 0, 14, 0, 600.00));
        graph.addEdge(Train("G103", 1, 2, 10, 0, 14, 0, 550.00));
        
        auto edges = graph.getEdgesFrom(1);
        ASSERT_EQ(3, edges.size());
    });
    
    suite.addTest("Graph删除边", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        graph.addEdge(Train("G102", 1, 3, 9, 0, 14, 0, 600.00));
        
        graph.removeEdge("G101");
        
        auto edges = graph.getEdgesFrom(1);
        ASSERT_EQ(1, edges.size());
        ASSERT_EQ("G102", edges[0].train.getTrainNo());
    });
    
    suite.addTest("Graph删除城市相关边", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        graph.addEdge(Train("G102", 2, 1, 9, 0, 13, 0, 500.00));
        graph.addEdge(Train("G103", 2, 3, 10, 0, 14, 0, 400.00));
        
        graph.removeEdgesForCity(1);
        
        auto edgesFrom1 = graph.getEdgesFrom(1);
        auto edgesFrom2 = graph.getEdgesFrom(2);
        
        ASSERT_EQ(0, edgesFrom1.size());
        ASSERT_EQ(1, edgesFrom2.size());  // 只剩 G103
    });
    
    suite.addTest("Graph检查直达列车", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        
        ASSERT_TRUE(graph.hasDirectTrain(1, 2));
        ASSERT_FALSE(graph.hasDirectTrain(2, 1));
        ASSERT_FALSE(graph.hasDirectTrain(1, 3));
    });
    
    suite.addTest("Graph获取所有边", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        graph.addEdge(Train("G102", 2, 3, 9, 0, 14, 0, 600.00));
        graph.addEdge(Train("G103", 3, 1, 10, 0, 15, 0, 400.00));
        
        auto allEdges = graph.getAllEdges();
        ASSERT_EQ(3, allEdges.size());
    });
    
    suite.addTest("Graph清空", []() {
        Graph graph;
        graph.addEdge(Train("G101", 1, 2, 8, 0, 12, 0, 500.00));
        graph.addEdge(Train("G102", 2, 3, 9, 0, 14, 0, 600.00));
        
        graph.clear();
        
        auto allEdges = graph.getAllEdges();
        ASSERT_EQ(0, allEdges.size());
    });
    
    suite.addTest("Graph空图查询", []() {
        Graph graph;
        
        auto edges = graph.getEdgesFrom(1);
        ASSERT_EQ(0, edges.size());
        ASSERT_FALSE(graph.hasDirectTrain(1, 2));
    });
    
    suite.run();
}
