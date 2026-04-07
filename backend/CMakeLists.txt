cmake_minimum_required(VERSION 3.16)
project(TrafficConsultation VERSION 2.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 设置输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# 包含头文件目录
include_directories(${CMAKE_SOURCE_DIR}/include)

# 收集核心源文件（不包含main.cpp）
set(CORE_SOURCES
    src/City.cpp
    src/Train.cpp
    src/Flight.cpp
    src/TimeUtils.cpp
    src/Graph.cpp
    src/CityManager.cpp
    src/TrainManager.cpp
    src/FlightManager.cpp
    src/PathFinder.cpp
    src/ConsoleUI.cpp
    src/Logger.cpp
)

# 创建核心库
add_library(traffic_core STATIC ${CORE_SOURCES})

# 创建主程序可执行文件
add_executable(traffic_consultation src/main.cpp)
target_link_libraries(traffic_consultation traffic_core)

# ============ 测试配置 ============
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    
    # 收集测试源文件
    set(TEST_SOURCES
        tests/TestMain.cpp
        tests/TestCity.cpp
        tests/TestTrain.cpp
        tests/TestFlight.cpp
        tests/TestTimeUtils.cpp
        tests/TestGraph.cpp
        tests/TestPathFinder.cpp
    )
    
    # 创建测试可执行文件
    add_executable(traffic_tests ${TEST_SOURCES})
    target_include_directories(traffic_tests PRIVATE ${CMAKE_SOURCE_DIR}/tests)
    target_link_libraries(traffic_tests traffic_core)
    
    # 添加测试
    add_test(NAME UnitTests COMMAND traffic_tests)
endif()

# 安装规则
install(TARGETS traffic_consultation DESTINATION bin)
install(DIRECTORY data/ DESTINATION data)

# 复制数据文件到构建目录
file(COPY ${CMAKE_SOURCE_DIR}/data DESTINATION ${CMAKE_BINARY_DIR})

# 打印配置信息
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "Build tests: ${BUILD_TESTS}")
