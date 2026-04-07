# 全国交通咨询模拟系统 - 设计文档

## 1. 系统架构

```mermaid
flowchart TD
    subgraph UI["用户交互层"]
        A[命令行界面 CLI]
    end
    
    subgraph Core["核心业务层"]
        B[城市管理模块]
        C[列车时刻表管理模块]
        D[路径查询模块]
    end
    
    subgraph Algorithm["算法层"]
        E[Dijkstra最短路径算法]
        F[时间计算引擎]
        G[费用计算引擎]
    end
    
    subgraph Data["数据层"]
        H[图存储结构-邻接表]
        I[城市数据]
        J[列车时刻数据]
    end
    
    A --> B
    A --> C
    A --> D
    B --> I
    C --> J
    D --> E
    D --> F
    D --> G
    E --> H
    F --> J
    G --> J
    H --> I
    H --> J
```

## 2. 数据结构设计

```mermaid
erDiagram
    CITY {
        int id PK "城市ID"
        string name "城市名称"
    }
    
    TRAIN {
        string trainNo PK "列车车次"
        int fromCity FK "出发城市ID"
        int toCity FK "到达城市ID"
        string departTime "出发时间 HH:MM"
        string arriveTime "到达时间 HH:MM"
        float price "票价"
    }
    
    CITY ||--o{ TRAIN : "出发"
    CITY ||--o{ TRAIN : "到达"
```

## 3. 核心算法

### 3.1 图的存储 - 邻接表
- 使用 `unordered_map<int, vector<Edge>>` 存储邻接表
- Edge 包含：目标城市、列车信息、权重（时间/费用）

### 3.2 最短路径 - Dijkstra算法
- 最快到达：权重 = 行程时间 + 等待时间
- 最省钱：权重 = 票价

### 3.3 时间计算
- 等待时间 = 列车出发时间 - 到达当前站时间
- 若出发时间早于到达时间，视为次日发车，等待时间 += 24小时
- 行程时间 = 到达时间 - 出发时间（考虑跨天）

## 4. 模块接口设计

### 4.1 城市管理模块 (CityManager)
| 方法 | 描述 |
|------|------|
| `addCity(name)` | 添加城市 |
| `removeCity(id)` | 删除城市 |
| `getCityById(id)` | 根据ID获取城市 |
| `getCityByName(name)` | 根据名称获取城市 |
| `listCities()` | 列出所有城市 |

### 4.2 列车管理模块 (TrainManager)
| 方法 | 描述 |
|------|------|
| `addTrain(...)` | 添加列车 |
| `removeTrain(trainNo)` | 删除列车 |
| `getTrainsByFrom(cityId)` | 获取从某城市出发的列车 |
| `listTrains()` | 列出所有列车 |

### 4.3 路径查询模块 (PathFinder)
| 方法 | 描述 |
|------|------|
| `findFastestPath(from, to, startTime)` | 查找最快路径 |
| `findCheapestPath(from, to)` | 查找最省钱路径 |

## 5. 用户交互流程

```mermaid
flowchart TD
    A[启动系统] --> B{主菜单}
    B -->|1| C[城市管理]
    B -->|2| D[列车管理]
    B -->|3| E[路径查询]
    B -->|0| F[退出系统]
    
    C --> C1[添加城市]
    C --> C2[删除城市]
    C --> C3[查看城市列表]
    C --> B
    
    D --> D1[添加列车]
    D --> D2[删除列车]
    D --> D3[查看列车时刻表]
    D --> B
    
    E --> E1[输入起点/终点]
    E1 --> E2[选择优化策略]
    E2 --> E3[输入出发时间]
    E3 --> E4[显示最优路径]
    E4 --> B
```

## 6. 文件结构

```
backend/
├── CMakeLists.txt          # CMake构建配置
├── Dockerfile              # Docker构建文件
├── include/                # 头文件
│   ├── City.h              # 城市类
│   ├── Train.h             # 列车类
│   ├── Graph.h             # 图结构
│   ├── CityManager.h       # 城市管理
│   ├── TrainManager.h      # 列车管理
│   ├── PathFinder.h        # 路径查询
│   ├── TimeUtils.h         # 时间工具
│   └── ConsoleUI.h         # 控制台界面
├── src/                    # 源文件
│   ├── main.cpp            # 程序入口
│   ├── City.cpp
│   ├── Train.cpp
│   ├── Graph.cpp
│   ├── CityManager.cpp
│   ├── TrainManager.cpp
│   ├── PathFinder.cpp
│   ├── TimeUtils.cpp
│   └── ConsoleUI.cpp
└── data/                   # 初始数据
    └── init_data.txt       # 预置城市和列车数据
```
