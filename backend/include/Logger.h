#ifndef LOGGER_H
#define LOGGER_H

#include <string>
#include <fstream>
#include <mutex>
#include <memory>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <iostream>

/**
 * 日志级别枚举
 */
enum class LogLevel {
    DEBUG = 0,
    INFO = 1,
    WARN = 2,
    ERROR = 3,
    FATAL = 4
};

/**
 * 日志系统 - 单例模式
 * 支持文件日志和控制台输出
 */
class Logger {
private:
    static std::unique_ptr<Logger> instance;
    static std::mutex instanceMutex;
    
    std::ofstream logFile;
    std::mutex logMutex;
    LogLevel minLevel;
    bool consoleOutput;
    bool fileOutput;
    std::string logFilePath;
    
    Logger();
    
    std::string getLevelString(LogLevel level) const;
    std::string getTimestamp() const;
    std::string formatMessage(LogLevel level, const std::string& module, 
                              const std::string& message) const;

public:
    ~Logger();
    
    // 禁止拷贝和赋值
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;
    
    // 获取单例实例
    static Logger& getInstance();
    
    // 初始化日志系统
    void init(const std::string& logPath = "logs/app.log", 
              LogLevel level = LogLevel::INFO,
              bool console = true, 
              bool file = true);
    
    // 关闭日志系统
    void shutdown();
    
    // 设置日志级别
    void setLevel(LogLevel level);
    
    // 日志记录方法
    void log(LogLevel level, const std::string& module, const std::string& message);
    void debug(const std::string& module, const std::string& message);
    void info(const std::string& module, const std::string& message);
    void warn(const std::string& module, const std::string& message);
    void error(const std::string& module, const std::string& message);
    void fatal(const std::string& module, const std::string& message);
};

// 便捷宏定义
#define LOG_DEBUG(module, msg) Logger::getInstance().debug(module, msg)
#define LOG_INFO(module, msg) Logger::getInstance().info(module, msg)
#define LOG_WARN(module, msg) Logger::getInstance().warn(module, msg)
#define LOG_ERROR(module, msg) Logger::getInstance().error(module, msg)
#define LOG_FATAL(module, msg) Logger::getInstance().fatal(module, msg)

#endif // LOGGER_H
